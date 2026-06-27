#!/usr/bin/env bash
set -euo pipefail
mkdir -p bin artifacts/crashes
clang -g -O1 -Wall -Wextra -Isrc \
  -fsanitize=address,undefined,fuzzer \
  harnesses/fuzz_packet.c src/packet_decoder.c \
  -o bin/fuzz_packet
printf 'built bin/fuzz_packet\n'
