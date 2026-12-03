#!/usr/bin/env bash
# Builds with coverage instrumentation, runs the tests and fails below 90 % line coverage.
set -euo pipefail

cd "$(dirname "$0")/.."
BUILD_DIR=${BUILD_DIR:-build-coverage}
GCOV=${GCOV:-gcov}

cmake -S . -B "${BUILD_DIR}" -DENABLE_COVERAGE=ON
cmake --build "${BUILD_DIR}" --target audio_tests
"${BUILD_DIR}/audio_tests"
gcovr -r . --object-directory "${BUILD_DIR}" --gcov-executable "${GCOV}" \
    --filter 'src/' --exclude 'src/main.cpp' --xml coverage.xml --print-summary --fail-under-line 90
