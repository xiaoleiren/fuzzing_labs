# Crash Triage Rubric

Each criterion is scored 0--3.

| Criterion | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
| Symptom / trigger / root cause | Missing or wrong | Identifies crash only | Identifies trigger but weak root cause | Clearly separates symptom, trigger, and root cause |
| Security relevance | Missing | Over/under-classifies without rationale | Plausible classification with weak rationale | Correct classification with evidence |
| Duplicate classification | Missing | Uses filename only | Uses stack hash only | Uses stack hash plus control-flow or invariant evidence |
| Violated invariant | Missing | Restates crash | Gives partial invariant | States invariant and how input violates it |

Full credit for duplicate classification requires a defensible rationale, not a specific instructor-preferred label.
