# Artifact Manifest

This manifest is intended for anonymous review and later GitHub/Zenodo release.

## Reproducible components

- Vulnerable packet decoder with five seeded bug families.
- Reference fixed decoder for instructor verification.
- libFuzzer and ASan/UBSan harnesses.
- CBMC-oriented harness for bounded reasoning.
- 20 valid seed payloads and 5 deterministic fallback crashing inputs.
- Rubrics, worksheets, quiz template, reflection prompts, and grading notes.

## Non-included components

- Raw student submissions.
- Consent records.
- Grades or identifiable logs.
- Institution-specific IRB documents.

## Suggested repository checks before 4open.science submission

1. Create a public or private GitHub repository.
2. Upload the contents of this archive.
3. Confirm the following commands work in a clean container:
   - `make fuzzer repro`
   - `./scripts/run_fuzzer.sh 30`
   - `./scripts/run_asan_one.sh corpus/fallback_crashes/bug4_use_after_free.bin`
4. Add the GitHub URL to anonymous.4open.science.
5. Replace the placeholder artifact URL in the paper after the anonymous link is created.


## Additional validation/modeling files

- `src/packet_decoder_cbmc.c`: CBMC proof-view model with bounded loop stubs for selected library behavior.
- `scripts/self_check.sh`: reviewer/instructor sanity check for builds and fallback sanitizer reports.

- `harnesses/standalone_repro_fixed.c`: fixed-decoder reproduction harness used by self-check.
