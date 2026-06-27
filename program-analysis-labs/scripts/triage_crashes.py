#!/usr/bin/env python3
"""Run crashing inputs and group them by sanitizer stack hash."""
import hashlib
import os
import re
import subprocess
import sys
from pathlib import Path

if len(sys.argv) != 2:
    print("usage: triage_crashes.py artifacts/crashes", file=sys.stderr)
    sys.exit(2)

root = Path(sys.argv[1])
inputs = sorted([p for p in root.iterdir() if p.is_file()])
if not Path("bin/repro_packet").exists():
    subprocess.run(["bash", "scripts/run_asan_one.sh", "corpus/fallback_crashes/bug5_null_payload.bin"], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

rows = []
for inp in inputs:
    env = os.environ.copy()
    env["ASAN_OPTIONS"] = "abort_on_error=1:symbolize=1"
    env["UBSAN_OPTIONS"] = "halt_on_error=1"
    p = subprocess.run(["bin/repro_packet", str(inp)], text=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=env)
    stderr = p.stderr
    frames = []
    for line in stderr.splitlines():
        if re.search(r"#\d+", line):
            frames.append(re.sub(r"0x[0-9a-fA-F]+", "0xADDR", line.strip()))
        if len(frames) >= 8:
            break
    stack_text = "\n".join(frames) if frames else stderr[:500]
    h = hashlib.sha1(stack_text.encode("utf-8", errors="replace")).hexdigest()[:12]
    kind = "asan" if "AddressSanitizer" in stderr else "ubsan" if "runtime error" in stderr else "unknown"
    rows.append((inp.name, kind, h))

print("input,kind,stack_hash")
for r in rows:
    print(",".join(r))
