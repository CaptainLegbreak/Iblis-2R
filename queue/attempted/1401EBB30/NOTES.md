
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 10:11:42

# 0x1401EBB30 (lane 2r-l4k9)

Same function as the verified 0x1401EA0F0 (find the "ShowPreviousLadderSeasonToggle" child widget, walk its type chain
for sub_14067B4F0's type, return the checked byte at +0xA88). best.cpp is that sibling's source with the new string,
type getter and offset, and gives the sibling's exact codegen (97 B).

The original here is laid out differently: rbx is saved only after the null check (shrink-wrapped, at [rsp+0x30]), and
the null path returns rax (already 0) with no `xor al, al`. That looks like profile-guided layout, not a source
difference. A single-expression `return child && IsA(...) && checked` form is 101 B and no closer.
