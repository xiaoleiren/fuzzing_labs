# Validation Notes

This artifact was sanity-checked before packaging.

Validated checks:

- `make all` builds the libFuzzer target, ASan/UBSan reproduction harness, and CBMC proof-view syntax target.
- `scripts/self_check.sh` confirms that each fallback input triggers a sanitizer or UBSan report in the vulnerable decoder.
- `scripts/self_check.sh` also checks that the fixed decoder builds and does not emit sanitizer/UBSan reports for seed or fallback inputs.
- Python helper scripts compile with `python3 -m py_compile scripts/*.py`.

Notes:

- The vulnerable decoder is intentionally unsafe. Sanitizer crashes from files in `corpus/fallback_crashes/` are expected.
- The CBMC script requires an external CBMC installation. The included `src/packet_decoder_cbmc.c` is a proof-view model for classroom use; it is not a claim of complete parser correctness.
- If a host Clang/ASan installation behaves unusually, use Docker or run `CC=gcc ./scripts/self_check.sh` for the ASan reproduction checks.
