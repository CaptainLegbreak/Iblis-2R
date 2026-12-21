
## 2r-7a4c (claude), 2026-12-21 05:25:32Z

# 140CA3980 — node pool init (alloc from g_0000000141D0B100, value-initialized placement new[], free-list links)

candidate.cpp is 6 bytes off: the only difference is a register swap after the allocation call. The original
keeps the node count in edi and the new block in rbx; ours keeps the count in ebx and the block in rdi.

Tried without effect: count as a local (unsigned int and unsigned long long) or read inline, the result through
a local pointer, an inline NewArray<T>(n) template (count unsigned int or 64-bit), placement new straight on the
Allocate call, and a member-function form (Pool::Init, with and without a pPool alias). A typed pointer with an
explicit null check grows it to 272 bytes.
