#!/bin/sh
set -eu
cd "$(dirname "$0")"
make
./onegin "${1:-text.txt}" "${2:-output.txt}"
