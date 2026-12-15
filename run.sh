#!/usr/bin/env bash
# Run the built program (release), then wait for a key. Usage: ./run.sh
cd "$(dirname "$0")"

EXE="build/release/pendulum"

if [[ ! -x "$EXE" ]]; then
    echo "Error: $EXE not found. Run ./build.sh first." >&2
    read -n 1 -s -r -p "Press any key to continue..." || true
    echo
    exit 1
fi

"./$EXE"
code=$?

read -n 1 -s -r -p "Press any key to continue..." || true
echo
exit $code
