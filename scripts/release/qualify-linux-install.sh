#!/usr/bin/env bash
# Verify an installed release, using a local compositor and independent X11 server.
# Test tools must be installed by the qualification environment, not the package.
set -euo pipefail
prefix=$(realpath "$1")
expected_host=$2
source_dir=$(cd "$(dirname "$0")/../.." && pwd)
python3 "$source_dir/scripts/verify-installed-fbc.py" --prefix "$prefix" \
  --expected-host "$expected_host" --require-gfxlib --require-wayland
bash "$source_dir/test/cmake/wayland-driver-smoke.sh" "$prefix/bin/fbc"
bash "$source_dir/test/wayland/qualify.sh" "$prefix/bin/fbc" full
