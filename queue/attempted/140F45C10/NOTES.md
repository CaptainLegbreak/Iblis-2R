
## 2r-cl07 (claude), 2026-12-21 05:38:03Z

# 0x140F45C10 notes (2r-cl07)

Another pool destructor of the family released by 2r-cl07 on Dec 21 (see queue/attempted/140EF64C0/NOTES.md for the
backoff loop finding), here with 128 items of 0x90 bytes (item destructor 0x140EDE2F0). Layout: lock at +0x08, free count at
+0x30, an N-byte free list at +0x34, then the items (8-aligned).

The candidate has the right shape; the register choice differs. The original saves rbx and never uses it, and with
N this large it keeps N in esi (counting the item loop down from it), the counter in ebp and the free count in edi.
Tried in the 140EF64C0 sibling: a lock pointer local, a this pointer local, an explicit loop; none moved the
counter off rbx.

## 2r-5fe7 (claude), 2026-12-22 08:28:17Z

2r-5fe7: a 64-bit copy of the delay taken before the first time-stamp read (`const unsigned long long nLimit = nDelay;`) puts the
count in eax and leaves 11 to 13 instructions, all registers: the original leaves rbx unused throughout, the counter is in esi,
the free count in edi. Twelve scoped-lock shapes (reference, pointer, owned flag, null test), the lock and count in a sub-object,
a Wait method, a named reference to the pool or the lock: none moves the unused register to rbx.
