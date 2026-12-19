# syntax=docker/dockerfile:1
#
# AGNOS build userland for openpilot prebuilt builds (comma 3X / larch64).
#
# The base image is the AGNOS `system` partition imported verbatim from comma's
# official distribution CDN (see fetch-agnos-rootfs.sh and README.md). It is the
# exact userland the device boots, so the toolchain, libraries, and Python
# environment match the device bit for bit:
#
#   - clang / clang++ (the host compiler), arm-none-eabi-{gcc,objcopy,size}
#   - /usr/local/venv: the comma build venv (scons, cython, capnpc, numpy,
#     nanobind, eigen, raylib_nb, tinymesa, and every vendored openpilot
#     dependency: acados, capnproto, ffmpeg, json11, zstd, ...)
#   - uv, git (+ git-lfs), python3.12 with headers
#   - Qt5 (Core/Gui/Widgets/Charts), EGL/GLESv2/GL, libdrm/libgbm
#   - OpenCL (libOpenCL + Adreno userspace)
#
# `/AGNOS` is present, so SConstruct's `COMMA_HARDWARE = os.path.isfile('/AGNOS')`
# resolves and `uname -m == aarch64` is classified as `arch = "comma_arm64"`.
ARG AGNOS_BASE=ghcr.io/tjp507/openpilot-agnos-base:20.8-sunnypilot.1
FROM ${AGNOS_BASE}

LABEL org.opencontainers.image.source="https://github.com/TJP507/openpilot"
LABEL org.opencontainers.image.title="openpilot-agnos-build"
LABEL org.opencontainers.image.description="comma 3X (AGNOS) userland for building openpilot prebuilt trees"

ENV DEBIAN_FRONTEND=noninteractive

# /work is bind-mounted from the runner and may be owned by a different uid.
RUN git config --global --add safe.directory '*'
