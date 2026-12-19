# AGNOS build image + release pipeline (`ci/agnos/`)

A reproducible **comma 3X (AGNOS) build userland** as a container image, plus
the CI that builds openpilot's prebuilt tree inside it on GitHub-hosted arm64
runners. Implements the Option C build host: the source branch stays a true
source branch; CI compiles it and publishes the prebuilt tree.

The fork tracks `sunnypilot/sunnypilot` `master` (2026.003.000, openpilot 1.0
layout: sources under `openpilot/`, submodules for `msgq_repo` / `opendbc_repo`
/ `panda` / `rednose_repo` / `teleoprtc_repo` / `tinygrad_repo` /
`openpilot/sunnypilot/neural_network_data`, LFS-backed assets and models).

## Release flow

```
dev-c3x  --build-prebuilt.yaml-->  staging-c3x-ci  --(owner tests on device)-->
promote-release.yaml -->  staging-c3x  -->  release-c3x
```

- **dev-c3x** — true source. **No committed build outputs** (see below).
- **staging-c3x-ci** — CI-published prebuilt tree (built + stripped in the AGNOS
  image). Never hand-edited.
- **staging-c3x / release-c3x** — promoted from a tested `staging-c3x-ci` commit
  by `promote-release.yaml`. Promoting to `release-c3x` requires the
  `production` GitHub environment (manual approval).

Devices never compile. `staging-c3x-ci` is what the owner points the device at
to validate a build before promotion.

### Syncing with upstream

`dev-c3x` is an ordinary descendant of `sunnypilot/sunnypilot` `master`, so a
sync is a normal merge (never into `staging-c3x` / `release-c3x`):

```sh
git fetch upstream
git checkout dev-c3x && git merge upstream/master
```

After a sync, check: `openpilot/sunnypilot/common/version.h` (base version),
`openpilot/common/hardware/comma/agnos.json` (AGNOS pin), the panda staging
firmware pin (below), and `openpilot/sunnypilot/tylerpilot/settings_backup.py`
(the suite asserts its allow/deny lists against `openpilot/common/params_keys.h`).

## Versioning

`openpilot/sunnypilot/common/version.h` holds **only the fork base** (e.g.
`2026.003.000`). Every build appends a fork suffix to it:

| build | version string | composed by |
| --- | --- | --- |
| on-device source (`dev-c3x`) | `<base>-tp.dev` | `openpilot/common/version.py:get_version()` |
| CI-published (`staging-c3x-ci`) | `<base>-tp.<N>` | `build-prebuilt.yaml` (publish job) |

`N` starts at 1 and increments per base. It is derived from the
`ci/<base>-tp.<N>` tags that the publish job pushes for each published build, so
an `N` is never reused; the publish job holds the `publish-staging-c3x-ci`
concurrency lock, so two runs cannot pick the same `N`. `promote-release.yaml`
refuses to promote a commit whose `version.h` is `-tp.dev` or does not match
`^\d{4}\.\d{3}\.\d{3}-tp\.\d+$`, and refuses to re-tag an existing `v<version>`.
The promoted commit is copied unchanged — the version string never changes on
promotion.

The scheme is defined once, in `openpilot/sunnypilot/common/version_scheme.py`,
and shared by the runtime (`openpilot.common.version`) and the `ci/version`
helper:

```sh
ci/version base          # 2026.003.000
ci/version dev           # 2026.003.000-tp.dev
git ls-remote --tags origin 'refs/tags/ci/*' | cut -f2 | ci/version next   # next N
ci/version check 2026.003.000-tp.1   # exit 0 iff a published <base>-tp.<N>
```

Bumping the base (a sunnypilot sync) is just editing `version.h`; `N` restarts
at 1 for the new base.

## Why the AGNOS `system` partition

The build must run in the exact userland the device boots, or the artifacts
diverge (different clang, different vendored libraries, different Python). The
faithful, official source is sunnypilot's own AGNOS distribution. We pin it to
the entry that the `dev-c3x`'s `openpilot/common/hardware/comma/agnos.json`
expects:

| field | value |
| --- | --- |
| partition | `system` |
| url | `https://huggingface.co/sunnypilot/agnos/resolve/main/system-035b1f5a8fe1c41a0c4eecaaa06b8f0c131618620c65babe250af04aabf4f011.img.xz` |
| `hash` (decompressed Android-sparse image) | `087171b3819a383bde6fc67b82d4c81bd3f54a66c2cef377c641e527ac325078` |
| `hash_raw` (unsparsified ext4 partition) | `035b1f5a8fe1c41a0c4eecaaa06b8f0c131618620c65babe250af04aabf4f011` |
| `size` (unsparsified) | `2147483648` bytes |
| AGNOS `VERSION` / `BUILD` | `20.8-sunnypilot.1` / `8a17b6bc1d4ad599bdcca7b17695796a75dfb675` |

`fetch-agnos-rootfs.sh` downloads the `.xz`, verifies the decompressed sparse
image hash, unsparsifies it (mirroring the device's `agnos.py`) and verifies the
raw ext4 hash, then extracts the tree with `debugfs rdump` (no loop devices or
mount privileges). The extracted rootfs is imported as an arm64 image and the
`ci/agnos/Dockerfile` layers the CI bits on top.

### Bumping AGNOS

1. Update `openpilot/common/hardware/comma/agnos.json` on `dev-c3x` (as upstream
   does; `system/hardware/tici/agnos.json` is a symlink to it).
2. Update the pinned `url` / `hash` / `hash_raw` / `AGNOS_RAW_SIZE` at the top of
   `ci/agnos/fetch-agnos-rootfs.sh`, and `AGNOS_VERSION` in
   `.github/workflows/agnos-build-image.yaml` and the `AGNOS_BASE` default in
   `ci/agnos/Dockerfile`.
3. Re-run `agnos-build-image.yaml`, then pin the new digest in
   `build-prebuilt.yaml`'s `image` input default.

## What the image already contains

The AGNOS rootfs is a complete build userland, so the image adds almost nothing:

- `clang`/`clang++`, `arm-none-eabi-{gcc,objcopy,size}`, `ld`, `git`(+lfs),
  `uv`, `python3.12` + headers.
- `/usr/local/venv` — the comma build venv: `scons`, `cython`, `capnpc`,
  `nanobind`, `eigen`, `raylib_nb`, `tinymesa`, `numpy`, and every vendored
  openpilot dependency (`acados`, `capnproto`, `ffmpeg`, `json11`, `zstd`, …).
- Qt5 (Core/Gui/Widgets/Charts), EGL/GLESv2/GL, libdrm/libgbm, OpenCL.
- `/AGNOS` — makes `SConstruct` set `COMMA_HARDWARE=1` →
  `arch = "comma_arm64"`.

The image's only added layer is `git config --global --add safe.directory '*'`.
The modular modem daemon now ships in AGNOS itself (`/usr/comma/modem.py` +
`modem.service`); the fork no longer carries `system/hardware/tici/modem.py`.

## Clean source

`dev-c3x` must contain no build outputs; everything is regenerated by `scons` in
the AGNOS image. Compiled outputs (`.so`, `.o`, `.os`, `.a`, executables,
generated sources, `panda/board/obj/`, …) are gitignored, not committed.
Submodule sources are pinned by gitlink; LFS-tracked assets/models are pointers
in git and pulled by `lfs.py pull` during CI. `hwdec` (the dash cam HEVC helper)
is compiled from `openpilot/tools/dashcam/hwdec.cc` by `build-prebuilt.sh`
rather than committed as a binary.

`build-prebuilt.sh` asserts the key artifacts exist after the build, so a
missing regeneration fails the pipeline.

## Pinned panda firmware

`ci/agnos/panda-pinned/` holds the signed panda firmware (H7) exactly as
published on sunnypilot's prebuilt `staging` branch (v2026.003.000), with
`MANIFEST.sha256` and `SOURCE`. Because `panda` is an upstream submodule (not
modified in-tree), `ci/agnos/build-prebuilt.sh` copies these files over
`panda/board/obj/` after scons builds the tree.

**Why:** a source build produces a per-build, DEBUG-signed image
(`DEV-<short-commit>-DEBUG`, signed with `board/crypto/certs/debug`) whose RSA
signature changes every build. `pandad` re-flashes the panda whenever the
signature differs; that source-built DEBUG firmware is the suspected cause of
the dev-only cellular regression. Pinning keeps the exact published signature,
so `pandad` never re-flashes.

`build-prebuilt.sh` verifies `MANIFEST.sha256` and that
`Panda.get_signature_from_firmware(panda/board/obj/panda_h7.bin.signed)` (the
trailing 128 bytes) equals the pinned signature `9b2ea69bc94e1e11…`.

## Workflows

| workflow | trigger | does |
| --- | --- | --- |
| `agnos-build-image.yaml` | dispatch; `ci/agnos/{Dockerfile,fetch-agnos-rootfs.sh,unsparse.py}` change | builds + pushes `ghcr.io/tjp507/openpilot-agnos-build` |
| `build-prebuilt.yaml` | push to `dev-c3x`; dispatch | tests → build in the pinned image → strip → assign `<base>-tp.<N>` → publish `staging-c3x-ci` + tag `ci/<base>-tp.<N>` (`publish=false` for a dry run) |
| `promote-release.yaml` | dispatch | copy a tested commit to `staging-c3x`/`release-c3x` + tag `v<version>` (guarded; `production` env for release) |

All GitHub actions are pinned to full commit SHAs; the build image is pinned by
digest in `build-prebuilt.yaml`. Upstream's own `.github/workflows` are not
carried on the fork (the fork has its own `ci.yml` / release pipeline).

## Files

| file | purpose |
| --- | --- |
| `fetch-agnos-rootfs.sh` | download + verify + extract the pinned AGNOS rootfs |
| `unsparse.py` | Android-sparse → raw ext4 (mirrors device `agnos.py`) |
| `Dockerfile` | `FROM <imported AGNOS base>` + CI bits |
| `build-prebuilt.sh` | the in-container build (mirrors sunnypilot's build stage + fork pin/hwdec) |
| `compare-prebuilt.sh` | diff a built tree against a published prebuilt tree |
| `panda-pinned/` | pinned panda firmware files + `MANIFEST.sha256` + `SOURCE` |
| `../version` | `ci/version` — compose/validate fork versions (shared with the runtime) |

The release-tree file list comes from upstream's own
`tools/release/release_files.py` (present in the source tree now that the fork
tracks `master`), so there is no vendored copy to drift.

## Container notes

- `/etc/profile` activates `/usr/local/venv` and prepends `/usr/comma/shims` to
  `PATH`. The `uv`/`pip` shims are device-only: they remount `/`, resize the
  root filesystem, and remount `/tmp` (exit 32 in an unprivileged container).
  The build therefore calls `/usr/bin/uv` directly.
- `/etc/profile` also points `PYTHONPATH` at `/data/pythonpath` (the device's
  data partition, absent in the container); the build overrides `PYTHONPATH`.
- `build-prebuilt.sh` creates `/dev/ion` (msgq builds the ION vision buffers only
  when it exists) and mirrors upstream's `DEV=MOCK+QCOM` patch on
  `openpilot/selfdrive/modeld/SConscript` so warp kernels compile on the CPU.

## Reproduce locally

```sh
# 1. Extract the rootfs (needs e2fsprogs, xz-utils, python3; run as root)
sudo ci/agnos/fetch-agnos-rootfs.sh /tmp/agnos

# 2. Import it as an arm64 base image and build the CI image
sudo tar -C /tmp/agnos/rootfs --numeric-owner -cf - . \
  | docker import --platform linux/arm64 - ghcr.io/tjp507/openpilot-agnos-base:20.8-sunnypilot.1
docker build --platform linux/arm64 \
  --build-arg AGNOS_BASE=ghcr.io/tjp507/openpilot-agnos-base:20.8-sunnypilot.1 \
  -t ghcr.io/tjp507/openpilot-agnos-build:20.8-sunnypilot.1 -f ci/agnos/Dockerfile ci/agnos

# 3. Smoke test (arm64; use qemu/binfmt on x86_64)
docker run --rm --platform linux/arm64 ghcr.io/tjp507/openpilot-agnos-build:20.8-sunnypilot.1 \
  bash -c 'source /etc/profile; uname -m; cat /VERSION; clang --version | head -1; scons --version | head -1'
```
