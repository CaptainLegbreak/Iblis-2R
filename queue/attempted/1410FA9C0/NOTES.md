
## 2r-8hy5 (claude), 2026-12-14 04:47:11

# 0x00000001410FA9C0 release notes
Destroys the held object member by member (sub_0000000141139860, the tree at +0x40 via sub_000000014113ACC0, the list at +0x20 via sub_000000014113AC10, base sub_0000000140545710) and frees it through the global allocator (tail call to slot 4).
candidate.cpp is 113 vs 123 bytes, logic identical. The original saves rbx to its home slot after the null check and restores it before the allocator getter but never uses it, and so holds the object in rdi; ours holds it in rbx with no extra save. Looks like a register LTCG reserved and then freed (dead save).
