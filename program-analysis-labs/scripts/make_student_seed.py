#!/usr/bin/env python3
"""Derive a deterministic fuzzing seed from an anonymized student id."""
import hashlib
import sys
if len(sys.argv) != 2:
    print("usage: make_student_seed.py ANON_ID", file=sys.stderr)
    sys.exit(2)
h = hashlib.sha256(sys.argv[1].encode()).hexdigest()
print(int(h[:8], 16))
