#!/usr/bin/env python3
"""Extract lightweight metrics from a libFuzzer log.

This script is intentionally simple: it supports formative grading and instructor
inspection, not a full research-data pipeline.
"""
import re
import sys
from pathlib import Path

if len(sys.argv) != 2:
    print("usage: extract_fuzzer_metrics.py artifacts/fuzzer.log", file=sys.stderr)
    sys.exit(2)

text = Path(sys.argv[1]).read_text(errors="replace")
execs = []
coverage = []
for line in text.splitlines():
    m = re.search(r"#(\d+)\s+", line)
    if m:
        execs.append(int(m.group(1)))
    cov = re.search(r"cov:\s*(\d+)", line)
    if cov:
        coverage.append(int(cov.group(1)))

crash_markers = len(re.findall(r"ERROR: AddressSanitizer|runtime error:|Test unit written", text))
print("executions_last", execs[-1] if execs else "NA")
print("coverage_last", coverage[-1] if coverage else "NA")
print("crash_markers", crash_markers)
