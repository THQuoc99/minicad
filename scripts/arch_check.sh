#!/usr/bin/env bash
# Enforces architecture rules R1-R3 so mistakes are caught mechanically, not by review.
set -u
cd "$(dirname "$0")/.."
fail=0

if grep -rnE '#include *[<"](Q[A-Za-z]+|windows\.h|unistd\.h|sys/)' src/core; then
    echo "ARCH FAIL (R1): Qt/OS header included in src/core"; fail=1
fi
if grep -rnE '\bQ[A-Z][A-Za-z]+\b' src/core --include=*.h --include=*.cpp | grep -v '^\s*//'; then
    echo "ARCH FAIL (R1): Qt type used in src/core"; fail=1
fi
if grep -rnE '(^|[^_a-zA-Z])(new|delete) +[A-Za-z_(]' src/core src/ui src/platform \
    --include=*.h --include=*.cpp 2>/dev/null | grep -vE '//|placement|QObject|QWidget|parent'; then
    echo "ARCH FAIL (R2): bare new/delete; use std::make_unique"; fail=1
fi
if grep -rnE '#include *"(ui|platform)/' src/core; then
    echo "ARCH FAIL: core must not include ui/ or platform/"; fail=1
fi
find src tests -name '*.cpp' -o -name '*.h' | while read -r f; do
    n=$(wc -l < "$f"); [ "$n" -gt 300 ] && echo "ARCH WARN (R3): $f has $n lines (>300)"
done

[ "$fail" -eq 0 ] && echo "architecture OK"
exit "$fail"
