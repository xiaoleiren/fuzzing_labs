# Deterministic Grading Notes

The paper refers to deterministic grading support as the combination of:

1. fixed per-student random seeds;
2. fallback inputs after a fixed timeout;
3. grading discovery as completion and reasoning as rubric quality.

Suggested grading split:

| Component | Suggested weight |
|---|---:|
| Module A completion and log submission | 20% |
| Module B source-to-sink reasoning | 35% |
| Module C repair, CBMC interpretation, assumptions, residual risk | 35% |
| In-class reflection | 10% |

The exact weights can be changed; the key principle is to avoid grading students primarily by number of crashes found.
