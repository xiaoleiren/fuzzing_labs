# Paper-to-Artifact Crosswalk

| Paper element | Artifact location |
|---|---|
| 180-line packet decoder target | `src/packet_decoder.c` |
| Fuzzing harness | `harnesses/fuzz_packet.c` |
| ASan/UBSan reproduction harness | `harnesses/standalone_repro.c` |
| Fixed-decoder reproduction harness | `harnesses/standalone_repro_fixed.c` |
| CBMC harness | `harnesses/cbmc_harness.c` |
| CBMC proof-view decoder model | `src/packet_decoder_cbmc.c` |
| Reference fixed decoder for instructor inspection | `src/packet_decoder_fixed.c` |
| 20 valid seed payloads | `corpus/seeds/` |
| 5 fallback crashing inputs | `corpus/fallback_crashes/` |
| Source-to-sink worksheet | `worksheets/source_to_sink_worksheet.md` |
| CBMC assumption template | `worksheets/cbmc_assumption_template.md` |
| Evidence-type quiz | `quizzes/evidence_type_quiz.md` |
| Crash triage rubric | `rubrics/crash_triage_rubric.md` |
| Final report rubric | `rubrics/final_report_rubric.md` |
| Deterministic grading support | `grading/deterministic_grading_notes.md`, `scripts/make_student_seed.py`, `scripts/self_check.sh` |
| Instructor adoption guidance | `docs/instructor_guide.md` |
| Student data exclusion notice | `data/README_NO_STUDENT_DATA.md` |
