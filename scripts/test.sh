#!/usr/bin/env bash
# usage: ./scripts/test.sh [catch2 filter, e.g. "[shapes]" or "Line*"]
set -euo pipefail
cd "$(dirname "$0")/.."
export QT_QPA_PLATFORM=offscreen
if [ $# -gt 0 ]; then ./build/tests/minicad_tests "$@"; else ctest --test-dir build --output-on-failure; fi
