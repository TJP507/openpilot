#!/usr/bin/env bash
#
# Build the comma 3X (AGNOS / comma_arm64) prebuilt tree *inside* the AGNOS
# build image. Mirrors the build stage of sunnypilot's
# `.github/workflows/sunnypilot-build-prebuilt.yaml` (GitHub-hosted arm64
# runner): same environment setup, same release-tree assembly, same scons
# invocation, plus the fork's pinned panda firmware and hwdec helper.
#
# It produces the built tree and verifies that the key artifacts were
# regenerated from in-tree source (the source branch carries no committed
# build outputs) and that the pinned panda firmware is installed.
#
# Stripping / version.h / publishing happen in the workflow, on the runner.
#
# Env overrides:
#   REPO_DIR     repo checkout               (default /work)
#   BUILD_DIR    where the tree is assembled (default $REPO_DIR/build)
#   SCONS_CACHE  scons cache directory       (default /scons_cache)
set -euo pipefail

REPO_DIR="${REPO_DIR:-/work}"
BUILD_DIR="${BUILD_DIR:-$REPO_DIR/build}"
SCONS_CACHE="${SCONS_CACHE:-/scons_cache}"

echo "== AGNOS userland =="
# /etc/profile.d scripts are device-oriented and reference unbound vars, so
# relax `nounset` while sourcing the AGNOS profile.
# shellcheck disable=SC1091
set +u
source /etc/profile   # activates /usr/local/venv (scons/cython/capnpc/arm-none-eabi-*)
set -u
echo "uname -m: $(uname -m)"
if [ -f /AGNOS ]; then echo "/AGNOS present -> COMMA_HARDWARE=1 (arch=comma_arm64)"; else echo "ERROR: /AGNOS missing" >&2; exit 1; fi
echo -n "AGNOS version: "; cat /VERSION || true
clang --version | head -1
echo -n "scons: "; scons --version | grep -i 'script' | head -1 || true

echo "== python environment (mirrors upstream) =="
export UV_PROJECT_ENVIRONMENT="${HOME}/venv"
export UV_PYTHON_PREFERENCE=managed
export UV_PYTHON_INSTALL_DIR="${HOME}/uv/python"
export VIRTUAL_ENV="${UV_PROJECT_ENVIRONMENT}"
# Use the real binary, not /usr/comma/shims/uv: the shim remounts/resizes the
# root filesystem and needs privileges a plain container does not have. The
# AGNOS venv already contains every dependency, so a failure here is non-fatal.
/usr/bin/uv sync || echo "WARNING: 'uv sync' failed; continuing with the AGNOS venv"
# tinymesa is needed by openpilot/selfdrive/modeld/SConscript. The AGNOS venv
# ships it; install into the AGNOS venv only if it is missing.
if ! python3 -c "import tinymesa" >/dev/null 2>&1; then
  /usr/bin/uv pip install --python /usr/local/venv/bin/python3 -q tinymesa==25.2.7.2 \
    || echo "WARNING: could not install tinymesa"
fi

echo "== assemble release tree =="
cd "$REPO_DIR"
mkdir -p "$BUILD_DIR" "$SCONS_CACHE"
export PYTHONPATH="$BUILD_DIR:$BUILD_DIR/msgq_repo:$BUILD_DIR/opendbc_repo:$BUILD_DIR/rednose_repo:$BUILD_DIR/teleoprtc_repo:$BUILD_DIR/tinygrad_repo"
./tools/release/release_files.py | xargs -0 cp -pR --parents -t "$BUILD_DIR" --

echo "== modeld warp kernel compile setup (mirrors upstream) =="
# scons passes the warp commands only PATH, TMPDIR and PYTHONPATH, so the mock
# goes into the command itself: the runner has no Adreno GPU to compile on.
sed -i "s/'DEV=QCOM /'DEV=MOCK+QCOM HCQ_RUNTIME_DEV=CPU:LLVM:arm64,cortex-a75,fp-armv8,sha2,lse,neon,crc,aes /" \
  "$BUILD_DIR/openpilot/selfdrive/modeld/SConscript"
grep -q "'DEV=MOCK+QCOM " "$BUILD_DIR/openpilot/selfdrive/modeld/SConscript"

echo "== build (-j$(nproc)) =="
cd "$BUILD_DIR"
# msgq builds the ION vision buffers only when /dev/ion exists; the device has one, the container does not.
touch /dev/ion
mkdir -p "$BUILD_DIR/tmp"
export TMPDIR="$BUILD_DIR/tmp"
SKIP_TINYGRAD_COMPILE=1 scons -j"$(nproc)" cache_dir="$SCONS_CACHE" --minimal

touch "$BUILD_DIR/prebuilt"

echo "== build hwdec helper =="
# Compiled from source at release time rather than committed to the repo.
${CXX:-clang++} -O2 -s -Wall -o "$BUILD_DIR/openpilot/tools/dashcam/hwdec" "$REPO_DIR/openpilot/tools/dashcam/hwdec.cc" -lpthread

echo "== verify regenerated artifacts =="
missing=0
check() {
  if [ -e "$BUILD_DIR/$1" ]; then echo "  ok   $1"; else echo "  MISSING $1"; missing=1; fi
}
check_if_any() {
  if compgen -G "$BUILD_DIR/$1" > /dev/null; then echo "  ok   $1"; else echo "  MISSING $1"; missing=1; fi
}
check openpilot/common/libparams_c.so
check_if_any 'msgq_repo/msgq/_ipc*.so'
check_if_any 'msgq_repo/msgq/visionipc/_visionipc*.so'
check rednose_repo/rednose/helpers/ekf_sym_pyx.so
check openpilot/selfdrive/locationd/models/generated/libcar.so
check openpilot/selfdrive/locationd/models/generated/libpose.so
check openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/libacados_ocp_solver_long.so
check openpilot/selfdrive/pandad/pandad
check openpilot/tools/dashcam/hwdec
[ "$missing" = 0 ] || { echo "ERROR: build did not regenerate expected artifacts" >&2; exit 1; }

echo "== install pinned panda firmware =="
PINNED_DIR="$REPO_DIR/ci/agnos/panda-pinned"
(cd "$PINNED_DIR" && sha256sum -c MANIFEST.sha256)
cp -f "$PINNED_DIR"/panda_h7.bin.signed "$PINNED_DIR"/bootstub.panda_h7.bin \
      "$PINNED_DIR"/body_h7.bin.signed "$PINNED_DIR"/bootstub.body_h7.bin \
      "$PINNED_DIR"/cert.h "$PINNED_DIR"/version "$BUILD_DIR/panda/board/obj/"
python3 - "$BUILD_DIR" "$PINNED_DIR" <<'PY'
import sys
build, pinned_dir = sys.argv[1], sys.argv[2]
def sig(path):
  with open(path, 'rb') as f:
    f.seek(-128, 2)
    return f.read(128)
built = sig(f"{build}/panda/board/obj/panda_h7.bin.signed")
pinned = sig(f"{pinned_dir}/panda_h7.bin.signed")
print("  built  signature:", built.hex())
print("  pinned signature:", pinned.hex())
assert built == pinned, "panda firmware signature does not match the pinned staging signature"
assert built[:8].hex() == "9b2ea69bc94e1e11", f"unexpected pinned signature prefix {built[:8].hex()}"
print("  OK: panda signature == 9b2ea69bc94e1e11… (matches pinned sunnypilot staging 2026.003.000)")
PY

echo "== panda/board/obj (should be the pinned files) =="
ls -la "$BUILD_DIR/panda/board/obj"
