# Program Analysis Lab Sequence Artifact

This repository contains an anonymized teaching artifact for the paper:

**Teaching Program Analysis through Fuzzing, Root-Cause Reasoning, and Bounded Evidence: An Experience Report**

The artifact is designed for reviewer inspection and instructor reuse. It includes a small vulnerable C packet decoder, libFuzzer/ASan/UBSan harnesses, a CBMC-oriented verification harness, seed corpora, fallback crashing inputs, rubrics, worksheets, reflection prompts, and lightweight analysis scripts.

## What is included

```text
src/                         C target used in the lab
harnesses/                   libFuzzer and CBMC harnesses
corpus/seeds/                20 valid packet payloads
corpus/fallback_crashes/     5 deterministic crashing inputs, one per seeded bug family
scripts/                     build/run/triage/metrics/self-check helpers
rubrics/                     triage and final-report rubrics
worksheets/                  source-to-sink worksheet and CBMC assumption template
quizzes/                     evidence-type pre/post quiz template
reflection/                  in-class reflection prompts
grading/                     grading guide and deterministic grading notes
data/                        README explaining that student data are not included
docs/                        instructor guide and target specification
```

## Quick start

```bash
./scripts/build_fuzzer.sh
./scripts/run_fuzzer.sh 60
./scripts/run_asan_one.sh corpus/fallback_crashes/bug1_stack_name_overflow.bin
python3 scripts/triage_crashes.py artifacts/crashes
python3 scripts/extract_fuzzer_metrics.py artifacts/fuzzer.log
./scripts/self_check.sh
```

For bounded checking, install CBMC and run:

```bash
./scripts/run_cbmc.sh
```

The CBMC harness is intended as a teaching scaffold rather than a proof of complete parser correctness. It checks bounded properties for inputs up to 64 bytes and loop unwinding bound 20, matching the assumptions discussed in the paper. The CBMC run uses `src/packet_decoder_cbmc.c`, a proof-view model that replaces selected standard-library behavior with bounded loops so students can discuss modeling assumptions explicitly.

## Deterministic grading support

The artifact implements deterministic grading support through:

1. fixed per-student RNG seeds;
2. deterministic fallback crashing inputs after a fixed timeout;
3. grading rubrics that separate discovery credit from reasoning quality.

## Review anonymization

This repository contains no student records, grades, identifiers, or raw submissions. The provided example logs and corpora are generated from the teaching target only. Before public release, update this README with the permanent GitHub/Zenodo DOI.


## Reviewer sanity checks

Run `./scripts/self_check.sh` to build the harnesses and confirm that each fallback input produces the expected sanitizer/UBSan class. If a host Clang/ASan installation is unusual, run the check inside the Docker container or set `CC=gcc` for the ASan reproduction step:

```bash
CC=gcc ./scripts/self_check.sh
```

`./scripts/run_fuzzer.sh TIME_LIMIT SEED` accepts an optional deterministic libFuzzer seed, for example `./scripts/run_fuzzer.sh 60 12345`.
