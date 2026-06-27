# Instructor Guide

## Suggested schedule

| Week | Activity | Student artifact |
|---|---|---|
| 1--1.5 | Module A: coverage-guided fuzzing | fuzzer log, coverage curve, minimized crash, short crash note |
| 1.5--2.5 | Module B: root-cause reasoning | ASan/UBSan trace and source-to-sink worksheet |
| 2.5--4 | Module C: bounded evidence | repair, CBMC harness/output, assumption statement, residual-risk paragraph |

## Minimal one-week adoption

1. Use Module A for hands-on fuzzing.
2. Use one fallback crash for a guided Module B exercise.
3. Demonstrate Module C with the reference fixed decoder and CBMC harness.

## Deterministic grading setup

- Assign each student an anonymized ID.
- Generate a seed with `scripts/make_student_seed.py ANON_ID`, then pass it to `scripts/run_fuzzer.sh TIME_LIMIT SEED`.
- Allow fuzzing for a fixed time window.
- Provide fallback inputs after the timeout. Fallback files are deterministic and mapped to the five seeded bug families.
- Grade discovery as completion and reasoning with rubrics.

## Common pitfalls

- Students may report the crashing line as the root cause.
- Students may treat high coverage as evidence of correctness.
- Students may report `VERIFICATION SUCCESSFUL` without stating CBMC bounds.
- Students may confuse fuzzing randomness with grading unfairness unless fallback inputs and rubrics are explained up front.


## Artifact validation

Before distributing the lab, run:

```bash
./scripts/self_check.sh
```

The script checks that all fallback inputs still trigger sanitizer/UBSan reports and that the fixed decoder builds. For local environments with nonstandard Clang/ASan behavior, use `CC=gcc ./scripts/self_check.sh` or the Docker container.
