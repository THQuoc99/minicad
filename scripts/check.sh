#!/usr/bin/env bash
# The single source of truth for "is the repo healthy". Prints one clear verdict line.
set -u
cd "$(dirname "$0")/.."
step() { echo "== $1"; }
die()  { echo "CHECK FAILED at: $1"; exit 1; }

step "architecture rules"; ./scripts/arch_check.sh || die "architecture"
step "build (warnings are errors)"; ./scripts/build.sh >build.log 2>&1 || { tail -n 40 build.log; die "build"; }
step "tests"; QT_QPA_PLATFORM=offscreen ctest --test-dir build --output-on-failure 2>&1 | tail -n 25
[ "${PIPESTATUS[0]}" -eq 0 ] || die "tests"
echo "CHECK PASSED"
