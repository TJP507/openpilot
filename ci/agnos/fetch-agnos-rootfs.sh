#!/usr/bin/env bash
#
# Fetch, verify, and extract the pinned AGNOS system rootfs.
#
# The comma 3X userland we build in is the AGNOS `system` partition. We take it
# verbatim from sunnypilot's AGNOS distribution, pinned to the exact entry that
# the `dev-c3x` source branch's `openpilot/common/hardware/comma/agnos.json`
# expects (the top-level `system/hardware/tici/agnos.json` is a symlink to it):
#
#   name:      system
#   url:       https://huggingface.co/sunnypilot/agnos/resolve/main/system-035b1f5a....img.xz
#   hash:      087171b3...  (SHA-256 of the decompressed Android-sparse image)
#   hash_raw:  035b1f5a...  (SHA-256 of the unsparsified ext4 partition)
#   size:      2147483648   (unsparsified partition size)
#
# Both hashes are verified. Extraction uses `debugfs rdump`, which reads the
# ext4 image directly and does not need loop devices or mount privileges.
#
# Requires: curl, xz, e2fsprogs (debugfs), python3. Run as root so ownership and
# special files are preserved in the extracted tree.
#
# Usage: fetch-agnos-rootfs.sh [workdir]   (rootfs lands in <workdir>/rootfs)
set -euo pipefail

AGNOS_SYSTEM_URL="https://huggingface.co/sunnypilot/agnos/resolve/main/system-035b1f5a8fe1c41a0c4eecaaa06b8f0c131618620c65babe250af04aabf4f011.img.xz"
AGNOS_SPARSE_SHA256="087171b3819a383bde6fc67b82d4c81bd3f54a66c2cef377c641e527ac325078"
AGNOS_RAW_SHA256="035b1f5a8fe1c41a0c4eecaaa06b8f0c131618620c65babe250af04aabf4f011"
AGNOS_RAW_SIZE=2147483648

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
workdir="${1:-$here/agnos-work}"
rootfs="$workdir/rootfs"

if [ "$(id -u)" -ne 0 ]; then
  echo "WARNING: not running as root; extracted ownership/special files may be lossy" >&2
fi

mkdir -p "$workdir"
cd "$workdir"

echo "== download AGNOS system image =="
curl -fSL --retry 3 --retry-delay 5 -o system.img.xz "$AGNOS_SYSTEM_URL"
ls -la system.img.xz

echo "== decompress + verify sparse-image hash =="
xz -dc system.img.xz > system.sparse.img
echo "${AGNOS_SPARSE_SHA256}  system.sparse.img" | sha256sum -c -
rm -f system.img.xz

echo "== unsparsify + verify raw ext4 hash =="
python3 "$here/unsparse.py" system.sparse.img system.raw.img "$AGNOS_RAW_SIZE" "$AGNOS_RAW_SHA256"
rm -f system.sparse.img

echo "== extract rootfs (debugfs rdump; no loop/mount needed) =="
rm -rf "$rootfs"
mkdir -p "$rootfs"
debugfs -R "rdump / $rootfs" system.raw.img
rm -f system.raw.img

echo "== done =="
echo -n "AGNOS VERSION: "; cat "$rootfs/VERSION" 2>/dev/null || echo "?"
echo -n "AGNOS BUILD:   "; cat "$rootfs/BUILD" 2>/dev/null | head -1 || echo "?"
if [ -f "$rootfs/AGNOS" ]; then
  echo "/AGNOS present -> COMMA_HARDWARE=1; SConstruct arch=comma_arm64"
else
  echo "ERROR: /AGNOS missing; SConstruct would not detect comma_arm64" >&2
  exit 1
fi
