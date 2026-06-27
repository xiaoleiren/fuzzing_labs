#!/usr/bin/env bash
set -euo pipefail
TIME_LIMIT="${1:-60}"
SEED_ARG="${2:-}"
mkdir -p artifacts/crashes
if [ ! -x bin/fuzz_packet ]; then ./scripts/build_fuzzer.sh; fi
EXTRA_ARGS=()
if [ -n "$SEED_ARG" ]; then EXTRA_ARGS+=("-seed=$SEED_ARG"); fi
ASAN_OPTIONS="symbolize=1:detect_leaks=0" \
UBSAN_OPTIONS="halt_on_error=1" \
  bin/fuzz_packet corpus/seeds \
  -max_total_time="$TIME_LIMIT" \
  -artifact_prefix=artifacts/crashes/ \
  "${EXTRA_ARGS[@]}" \
  2>&1 | tee artifacts/fuzzer.log
