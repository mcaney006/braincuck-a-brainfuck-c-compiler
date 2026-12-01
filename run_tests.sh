#!/bin/sh
# Rebuild cc.min.bf from src/, then check every tests/*.c against the system C compiler.
set -eu
cd "$(dirname "$0")"
mkdir -p build
# The annotated program is src/*.bf in order; cc.min.bf is that with every non-command removed.
cat src/*.bf > build/cc.bf
tr -cd '+\-<>[].,' < build/cc.bf > cc.min.bf
[ -x tools/bfi ] || rustc -O -o tools/bfi tools/bfi.rs
# 1. the annotated source must hold every pointer assertion and print the expected prelude
./tools/bfi -d build/cc.bf < /dev/null | cmp -s - tests/expected_prelude.s || { echo "FAIL prelude"; exit 1; }
echo "ok   prelude (annotated source, pointer assertions on)"
fail=0
for c in tests/*.c; do
    n=$(basename "$c" .c)
    ./bfcc "$c" "build/$n" 2> "build/$n.err" || { echo "FAIL $n (did not build)"; fail=1; continue; }
    set +e
    "build/$n" > "build/$n.out"; got=$?
    cc -w -o "build/$n.ref" "$c" && "build/$n.ref" > "build/$n.exp"; want=$?
    set -e
    if cmp -s "build/$n.out" "build/$n.exp" && [ "$got" = "$want" ]; then
        echo "ok   $n (exit $got, $(wc -l < "build/$n.out" | tr -d ' ') lines of output match)"
    else
        echo "FAIL $n"; fail=1
    fi
done
echo "cc.min.bf: $(wc -c < cc.min.bf | tr -d ' ') commands"
exit $fail
