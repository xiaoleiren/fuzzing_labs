# Module C CBMC Assumption Template

Use this template in your final report.

## Repair summary

- Bug repaired:
- Root cause addressed:
- Valid behavior preserved:

## Property

Write the assertion or property checked by CBMC.

```c
__CPROVER_assert(..., "...");
```

## Assumptions

| Assumption | Value in this lab | Why it matters |
|---|---|---|
| Input length bound | 64 bytes | Limits the checked input space |
| Loop unwinding bound | 20 | Limits repeated parser behavior |
| Harness stubs | `malloc`, `memcpy`, fuzzing entry removed | Defines the proof view of the code |
| Packet preconditions | Magic/version/header assumptions | Avoids checking irrelevant malformed prefixes |

## Output interpretation

- CBMC result:
- What claim is supported?
- What claim is not supported?
- Residual risks outside the bounded model:
