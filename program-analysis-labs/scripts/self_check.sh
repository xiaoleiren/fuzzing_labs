#!/usr/bin/env bash
set -euo pipefail

CC_BIN="${CC:-clang}"
echo "[self-check] compiler: $($CC_BIN --version | head -n 1)"
make clean >/dev/null
make fuzzer repro >/dev/null

mkdir -p artifacts/self_check
PASS=0
FAIL=0
for f in corpus/fallback_crashes/*.bin; do
  name=$(basename "$f")
  set +e
  ASAN_OPTIONS="symbolize=1:detect_leaks=0" UBSAN_OPTIONS="halt_on_error=1" \
    bin/repro_packet "$f" >"artifacts/self_check/${name}.out" 2>&1
  status=$?
  set -e
  if grep -Eq 'ERROR: AddressSanitizer|runtime error:|SEGV|heap-use-after-free|heap-buffer-overflow|stack-buffer-overflow|null pointer' "artifacts/self_check/${name}.out"; then
    echo "[self-check] expected sanitizer report: $name"
    PASS=$((PASS+1))
  else
    echo "[self-check] missing sanitizer report: $name (exit $status)" >&2
    FAIL=$((FAIL+1))
  fi
done

${CC:-clang} -g -O1 -Wall -Wextra -Isrc \
  harnesses/standalone_repro_fixed.c src/packet_decoder_fixed.c \
  -fsanitize=address,undefined -o bin/repro_packet_fixed
for f in corpus/seeds/* corpus/fallback_crashes/*; do
  set +e
  ASAN_OPTIONS="symbolize=1:detect_leaks=0" UBSAN_OPTIONS="halt_on_error=1" \
    bin/repro_packet_fixed "$f" >"artifacts/self_check/fixed_$(basename "$f").out" 2>&1
  fixed_status=$?
  set -e
  if grep -Eq 'ERROR: AddressSanitizer|runtime error:' "artifacts/self_check/fixed_$(basename "$f").out"; then
    echo "[self-check] fixed decoder produced sanitizer report on $f" >&2
    FAIL=$((FAIL+1))
  fi
done

echo "[self-check] fallback sanitizer checks passed: $PASS"
if [ "$FAIL" -ne 0 ]; then exit 1; fi
