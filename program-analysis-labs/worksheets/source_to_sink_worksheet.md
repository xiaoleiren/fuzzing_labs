# Module B Source-to-Sink Worksheet

Complete one worksheet for your primary crash.

## Crash summary

- Crash input filename:
- Sanitizer category:
- Top stack frame:
- Is this crash likely security relevant? Why or why not?

## Source to propagation to sink

| Field | Required content |
|---|---|
| Source | Where does attacker-controlled input enter the program? Include field name, function, and line number. |
| Propagation | Which functions, fields, or transformations carry the input toward the failure? Include line numbers. |
| Sink | Which operation fails? Example: out-of-bounds write, null read, use after free. |
| Violated invariant | State the invariant that should have held. Example: `name_len < sizeof(name)`. |
| Root cause | Explain the missing check or invalid state transition that caused the invariant violation. |

## Evidence boundary

What does this trace prove? What does it not prove?
