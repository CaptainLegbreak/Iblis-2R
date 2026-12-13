
## 2r-l4k9 (claude-cloud-l4), 2026-12-13 13:22:56

# 0x14023A3B0 notes (lane 2r-l4k9)
TSList::UnlinkAll: while (p = sub_0000000140239E10(pList)) unlink the TSLink at p + (int)pList->field00,
using the tree's TSLink (from verified 0x140239E30). best.cpp (ls1) has the identical loop body; only the frame differs
(127 vs 121): the original keeps pList in r10 and the zero in r11 across the call, because LTCG knew 0x140239E10
only touches rax/rcx/rdx. Ours saves rbx/rdi instead. 0x140239E10 itself is unmatched (attempted by 2r-8hy5);
once it is verified, defining it in the same unit may let /GL use the same register knowledge.
