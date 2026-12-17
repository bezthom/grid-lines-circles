#!/bin/sh
# From this directory use "sh reproduce.sh" for the central n=9 result.
# "sh reproduce.sh extended" also reproduces the other table rows.
set -eu
d=$(mktemp -d)
trap 'rm -rf "$d"' EXIT
cxx=${CXX:-g++}
"$cxx" -O3 -std=c++17 search.cpp -o "$d/search"
"$cxx" -O3 -std=c++17 audit.cpp -o "$d/audit"
test_run() {
    answer=$("$d/search" "$1" "$2")
    echo "$answer"
    echo "$answer" | grep -q "^$1 $2 all $3 "
}
test_run 9 16 0
"$d/search" 9 15 list > "$d/all.txt"
python3 check.py "$d/all.txt"
answer=$("$d/audit" 9 16)
echo "$answer"
test "$answer" = '9 16 0'
if [ "${1:-}" = extended ]; then
    for n in 4 5 6 7 8; do
        test_run "$n" "$((2*n-1))" 0
    done
    test_run 10 18 0
    test_run 11 20 0
fi
echo 'Checks passed.'
