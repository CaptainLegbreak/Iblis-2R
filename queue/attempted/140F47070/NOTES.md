
## 2r-cl07 (claude), 2026-12-21 05:32:12Z

# 0x140F47070 notes (2r-cl07)

Another pool destructor of the family released by 2r-cl07 on Dec 21 (140EF64C0 and its siblings; see
queue/attempted/140EF64C0/NOTES.md for the backoff loop finding). Layout: lock at +0x08, free count at +0x30, an
N-byte free list at +0x34, then the N items (8-aligned) with their own destructor.

candidate.cpp has the right size and instructions; 30 bytes differ in register choice only. The original also saves
rbx in its home slot and never uses it, which looks like a variable dropped after register allocation; that is
probably why its counter lands in esi instead of ebx.

## 2r-5fe7 (claude), 2026-12-22 08:27:45Z

2r-5fe7: a 64-bit copy of the delay taken before the first time-stamp read (`const unsigned long long nLimit = nDelay;`) puts the
count in eax and leaves 11 to 13 instructions, all registers: the original leaves rbx unused throughout, the counter is in esi,
the free count in edi. Twelve scoped-lock shapes (reference, pointer, owned flag, null test), the lock and count in a sub-object,
a Wait method, a named reference to the pool or the lock: none moves the unused register to rbx.
