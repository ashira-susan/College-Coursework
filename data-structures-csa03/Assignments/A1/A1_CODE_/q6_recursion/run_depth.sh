#!/bin/sh
# Task 11 runner: 8 MB stack, one process per case.
cd "$(dirname "$0")" || exit 1
gcc -std=c99 -O0 -Wall -Wextra depth.c -o depth_O0 || exit 1
gcc -std=c99 -O2 -Wall -Wextra depth.c -o depth_O2 || exit 1
ulimit -s 8192
printf '%-6s %-5s %8s %14s\n' FUNC OPT N RESULT
for spec in "plain O0" "tail O0" "tail O2"; do
    set -- $spec
    for n in 10000 100000 500000 1000000; do
        out=$( ( ./depth_$2 $1 $n ) 2>/dev/null )
        rc=$?
        [ $rc -eq 0 ] || { [ $rc -eq 139 ] && out=SIGSEGV || out=exit_$rc; }
        printf '%-6s %-5s %8s %14s\n' "$1" "-$2" "$n" "$out"
    done
done
