
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:28:24

## 2r-l7c7, 2026-12-19
SBO move of a type-erased value with 0x108 bytes inline (same helper family as 0x140C7BD90, without the initial
`pTo = 1` store). candidate.cpp is 12 bytes off: only the inline-flag test (`cmp [rsp+0x30],0; je`) comes before the
layout size/align loads in the original, after them in ours. Size and align must be locals (rbp across the allocator
call); the allocator slot is read into a register (vtable slot 1 read by hand). Putting the locals inside an
`if (bInline)` block moved the je but broke the register choice elsewhere.
