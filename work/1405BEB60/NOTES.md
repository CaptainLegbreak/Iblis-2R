# 1405BEB60 (Family 10 anchor)

Target size: 549 bytes. Four-line plan in candidate.cpp.

| # | Attempt | Ours (bytes) | Result |
|---|---------|--------------|--------|
| 1 | four-line plan draft with explicit cleanup | 454 | DIFF (size) |
| 2 | local pCallback, while loop, explicit cleanup | 555 | DIFF (size) |
| 3 | direct g_141A89298.Get() calls, while loop | 542 | DIFF (size) |
| 4 | local Tagged14005F1C0 copy | 552 | DIFF (size) |
| 5 | zero-initialized String_14006BE20 key | 555 | DIFF (size) |
| 6 | zero-initialized key + direct Get() | 542 | DIFF (size) |
| 7 | swap pA/pB declaration order | 555 | DIFF (size) |
| 8 | zero-initialized key + swapped pA/pB order | 555 | DIFF (size) |

Blocker: target has three chained unwind regions (1405BEB60..EB84, EB84..ED3C, ED3C..ED85), saves six callee-saved registers, and keeps the tagged callback value/bit in rbp/r14 across calls. The per-unit /O2 build has a single unwind region and fewer saved registers; all eight attempts stopped at size mismatch. Anchor not equal, so the four Family 10 members were not adapted.
