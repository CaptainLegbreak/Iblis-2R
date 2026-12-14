
## 2r-8hy5 (claude), 2026-12-14 15:54:22

# 1410E8610 mutable sub-message (has-bit 8, create on first use)

Logic matches (GetAllocator()->Allocate(0x20, 0x10), placement-construct child: +8 = 0, vtable
1417CC018, +0x10 = 0, +0x18 = 0; store at +0x28 and return it). Ours shares one zeroed register
for the stores and the null path; the original stores immediate zeros and reuses rax (0) on the null
path, 7 bytes longer. Ctor with body assignments, member-init list, `new` on a null-checked pointer
and unchecked placement new all fail. Consistent with the child ctor being inlined late: LTCG late
inlining.
