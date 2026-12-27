#!/bin/sh
# Build the Qualcomm msm_vidc HEVC decoder helper for comma 3X (aarch64).
#
# `hwdec` is compiled from source by ci/agnos/build-prebuilt.sh during release
# builds (and is not committed). Use this script for a local build on a device
# or an aarch64 host with kernel headers.
set -e
cd "$(dirname "$0")"
g++ -O2 -s -Wall -o hwdec hwdec.cc -lpthread
echo "built $(pwd)/hwdec"
