
## 2r-7a4c (claude), 2026-12-14 00:46:32

# 14066E350

Constructor: base constructor sub_140666EE0(this, a, b), vtable g_14173EAC0, zeroes +0x88 (dword) and +0x8C (word),
constructs five InlineString16 at +0x90, then zeroes +0x158 (dword), +0x160 (qword) and +0x50 (word).

Best candidate (candidate.cpp) is 123 bytes against 118. Everything matches except zero handling:
ours keeps a zero in rbp (extra save/restore) and stores it everywhere; the original stores immediates
before the loop and reuses rbx (the loop counter, known 0 after `sub rbx,1; jne`) after it.

Tried: placement new (adds a null check), derived-class constructor with default member initializers,
explicit Init struct constructor call, explicit counted loop, float at +0x88, the counter value stored
explicitly after the loop (folded back to a constant). None moved the zero out of rbp.
