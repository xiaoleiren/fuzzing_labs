#!/usr/bin/env bash
set -euo pipefail
INPUT="${1:?usage: scripts/minimize_crash.sh crash-input}"
mkdir -p artifacts/minimized
if [ ! -x bin/fuzz_packet ]; then ./scripts/build_fuzzer.sh; fi
bin/fuzz_packet -minimize_crash=1 "$INPUT" -artifact_prefix=artifacts/minimized/ 2>&1 | tee artifacts/minimize.log
