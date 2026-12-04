#!/usr/bin/env bash
# Static analysis: formatting, cppcheck and cyclomatic complexity (max 5 per function).
set -euo pipefail

cd "$(dirname "$0")/.."
SOURCES=$(find include src tests -name '*.cpp' -o -name '*.hpp')

clang-format --dry-run --Werror ${SOURCES}
cppcheck --enable=warning,style,performance,portability --std=c++17 --error-exitcode=1 \
    --inline-suppr --suppress=missingIncludeSystem --suppress=unusedFunction \
    --suppress=useStlAlgorithm --suppress=functionStatic -I include src tests
lizard -C 5 -L 20 -w src include tests
