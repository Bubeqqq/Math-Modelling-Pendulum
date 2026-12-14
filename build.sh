#!/usr/bin/env bash
# Configure and build the project (release). Usage: ./build.sh
set -euo pipefail

cd "$(dirname "$0")"

if ! command -v cmake >/dev/null 2>&1; then
    echo "Error: cmake not found (Arch: sudo pacman -S cmake ninja base-devel)" >&2
    exit 1
fi

cmake --preset release
cmake --build --preset release
