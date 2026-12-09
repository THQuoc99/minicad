#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
GEN=""; command -v ninja >/dev/null && GEN="-G Ninja"
cmake -S . -B build $GEN -DCMAKE_BUILD_TYPE=Debug -DMINICAD_WERROR=ON
cmake --build build -j
