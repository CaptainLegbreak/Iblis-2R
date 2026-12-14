
## 2r-8hy5 (claude), 2026-12-14 16:28:40

Same per-element field callback family as 0x140FC9F70..0x140FCA510 (kind 0x19 or 0x21 here, output vtable slots 8..15).
Best source takes the range by const reference with a named copy in the matching branch, which gives the original's movups self-copy. Still 129 vs 137: the original loads the stack 5th argument and its vtable inside each branch, ours hoists both above the branch. Tried a by-value range, base-class slicing, a GetRange() helper, a shared local with one call, and a named empty local.
