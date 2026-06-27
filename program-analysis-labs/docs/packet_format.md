# `packet-audit` Target Specification

The target is a simplified network packet decoder designed for a four-week program-analysis lab sequence.

## Packet layout

| Offset | Field | Size | Meaning |
|---:|---|---:|---|
| 0 | magic | 4 | ASCII `PAUD` |
| 4 | version | 1 | Must be `1` |
| 5 | message type | 1 | Selects parser path |
| 6 | flags | 1 | Optional behavior flags |
| 7 | header length | 1 | Header boundary, minimum 12 |
| 8 | payload length | 2 | Little-endian payload length |
| 10 | name length | 1 | Optional name length |
| 11 | route count | 1 | Number of route records |
| 12+ | body | variable | Optional name/routes/payload |

## Seeded bug families

| ID | Family | Intended lesson |
|---|---|---|
| B1 | Stack buffer overflow | Crashing instruction is not the root cause; missing bounds check is. |
| B2 | Heap buffer overflow | Allocation size and copy size must be reasoned about together. |
| B3 | Integer truncation to out-of-bounds write | Coverage can reach a path without making arithmetic assumptions safe. |
| B4 | Use-after-free | State transitions can invalidate later evidence. |
| B5 | Null pointer dereference | Not every crash is equally security relevant. |

The lab manual tells students that five bugs exist but does not reveal their locations.
