#!/usr/bin/env bash
set -euo pipefail

sudo apt-get update
sudo apt-get install -y curl python3 unzip

# The default target installs native tools, builds and checks libagon.a,
# and packages the Linux x86_64 archive.
make -j"$(nproc)"

for platform in Linux_aarch64 Darwin_arm64; do
  ./get-tools.sh "$platform"
  os=$(echo "${platform%_*}" | tr '[:upper:]' '[:lower:]')
  make package OS_NAME="$os" ARCH="${platform#*_}"
done
