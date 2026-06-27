#!/usr/bin/env bash
set -euo pipefail
if ! command -v cbmc >/dev/null 2>&1; then
  echo "CBMC not found. Install CBMC v5.95 or newer, then rerun this script." >&2
  exit 127
fi
cbmc harnesses/cbmc_harness.c src/packet_decoder_cbmc.c \
  -Isrc --unwind 20 --bounds-check --pointer-check --memory-leak-check \
  --trace
