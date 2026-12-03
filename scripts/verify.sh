#!/usr/bin/env sh
set -eu

BUILD_DIR="${BUILD_DIR:-build}"
JOBS="${JOBS:-4}"

cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" -j "$JOBS"

( cd "$BUILD_DIR" && ctest --output-on-failure )

mkdir -p results
(
  cd "$BUILD_DIR"
  if [ -x ./apps/shocklab_info ]; then
    ./apps/shocklab_info | tee ../results/shocklab_info.log
  fi
)

printf 'Verification finished. Logs are in results/.\n'
