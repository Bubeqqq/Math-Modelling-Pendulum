#!/usr/bin/env bash
# Configure and build the project (release). Usage: ./build.sh
set -euo pipefail

cd "$(dirname "$0")"

terminate() {
    read -n 1 -s -r -p "Press any key to continue..." || true
    echo
    exit 1
}

if ! command -v cmake >/dev/null 2>&1; then
    echo "Error: cmake not found (Arch: sudo pacman -S cmake ninja base-devel)" >&2
    terminate
fi

cmake --preset release || terminate
cmake --build --preset release || terminate

find . -maxdepth 4 -name "compile_commands.json" -not -path "./compile_commands.json" -exec ln -sf {} compile_commands.json \;