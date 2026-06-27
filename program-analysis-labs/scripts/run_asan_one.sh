#!/usr/bin/env bash
set -euo pipefail
INPUT="${1:?usage: scripts/run_asan_one.sh input.bin}"
mkdir -p bin artifacts
${CC:-clang} -g -O1 -Wall -Wextra -Isrc \
  -fsanitize=address,undefined \
  harnesses/standalone_repro.c src/packet_decoder.c \
  -o bin/repro_packet
ASAN_OPTIONS="symbolize=1:detect_leaks=0" \
UBSAN_OPTIONS="halt_on_error=1" \
  bin/repro_packet "$INPUT"
