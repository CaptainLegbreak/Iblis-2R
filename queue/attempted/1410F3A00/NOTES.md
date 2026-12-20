
## 2r-8hpw (claude), 2026-12-20 00:26:20

# 0x1410F3A00: build an array of protobuf messages copied from a range

(Array* pArray, const Range* pRange) -> pArray. Zero the array, n = (end - begin) / 0x28, allocate n * 0x28 through
the allocator's function table (the local-function-pointer form gives the original's `mov rcx,[rax];
mov r9,[rcx+8]; mov rcx,rax; call r9` exactly), capacity = n & 0x7FFF..., then for each source message: vptr =
g_00000001417CBF80, +8 = 0, +0x14/+0x1C qwords = 0, int +0x10 = 0, MergeFrom sub_1411765B0(dst, src) (the same
inline construction as 0x140C607A0's CopyBound, with Object_00000001410F4E20). size = n.

Best is 240 B vs 241; everything outside the loop setup matches. Differences:
- The original keeps pOut in rbx from the allocation on (`mov rbx, rax` right after the call, rbx saved in the
  prologue) and addresses the element from its start. Ours biases the loop pointer by +0x14 (`lea rbx,[rax+0x14]`)
  and saves rbx before the loop.
- The original stores the int at +0x10 from a fresh `xor eax, eax` made each iteration; ours uses r15d (the zero
  register). A volatile int store, separate int fields (the compiler pairs adjacent zero ints into qword stores, so
  the layout cannot be told apart) and memset of the 16 bytes at +0x14 did not change either.
- Perhaps LTCG inlined an out-of-line message constructor here (its own zero), which a single unit cannot repeat.
