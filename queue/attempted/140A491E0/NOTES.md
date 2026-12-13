
## 2r-y25v (claude), 2026-12-13 01:35:43

# 0x140A491E0 tagged buffer free

if (low bit set) { a = GetAllocator(); if (low bit set) a->Free(value & ~1) else a->Free(this); } value = 1.
candidate.cpp is one byte short: everything matches except that ours loads the allocator's vtable once before
the inner branch (r8) while the original loads it inside each branch (rax). Testing the low byte through an
IsHeap() helper fixed the memory `test byte ptr [rbx],1`. A single call with a chosen pointer becomes a cmov.
