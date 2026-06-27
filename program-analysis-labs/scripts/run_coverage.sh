#!/usr/bin/env bash
set -euo pipefail
mkdir -p bin coverage/profraw coverage/html
${CC:-clang} -g -O1 -Wall -Wextra -Isrc \
  -fprofile-instr-generate -fcoverage-mapping \
  harnesses/standalone_repro.c src/packet_decoder.c \
  -o bin/repro_cov
rm -f coverage/profraw/*.profraw coverage/default.profdata
for f in corpus/seeds/* corpus/fallback_crashes/*; do
  LLVM_PROFILE_FILE="coverage/profraw/%p.profraw" bin/repro_cov "$f" >/dev/null 2>&1 || true
done
llvm-profdata merge -sparse coverage/profraw/*.profraw -o coverage/default.profdata
llvm-cov report bin/repro_cov -instr-profile=coverage/default.profdata src/packet_decoder.c | tee coverage/coverage.txt
llvm-cov show bin/repro_cov -instr-profile=coverage/default.profdata src/packet_decoder.c -format=html -output-dir=coverage/html
