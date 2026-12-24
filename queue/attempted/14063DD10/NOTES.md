
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:05:19

## 2r-l7c7, 2026-12-19
Finds the entry (name text at +0x10/+0x18) equal to the given text in the holder's list {ppData, nCount}, or null.
Compare is the CompareText of 0x140694FE0 (min length, memcmp, then (int)(nA - nB)).
Findings: memcmp must be an opaque call (`#pragma function(memcmp)`), or the list end is not re-read each
iteration; the name's length then pointer are read into locals after the empty test; the shrink-wrapped saves and
separate epilogues need the body split into an inline helper (`if (pList) return Find(...); return 0;` and in the
helper an early `return 0` for an empty list, then a do-while).
candidate.cpp then differs in registers: the original keeps the list in rsi (its only push) and the entry in r14,
returning through `mov rax, r14; jmp`; ours keeps the list in r14 and returns through a result in rsi, and uses
`sub ebx, ebp` for the length test where the original has `cmp ebx, ebp`. Tried: helper as free function and as a
list member, positive/negative guards, three do-while shapes, a for loop.
