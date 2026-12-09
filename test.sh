#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
CXX=${CXX:-g++}
mkdir -p build
flags=(-std=c++17 -Wall -Wextra -Wpedantic -Werror)
for target in lab4 legacy_tests new_tests; do
  "$CXX" "${flags[@]}" "$target.cpp" -o "build/$target"
done
cd build
status=0
./legacy_tests || status=1
./new_tests || status=1
exit "$status"
