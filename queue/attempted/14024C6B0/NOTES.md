
## 2r-5d28 (claude), 2026-12-21 07:36:30Z

# 0x14024C6B0

Move of an array of 200-byte entries {pData, nSize, nCapacity:63, bInline:1}: when the source owns a heap buffer it is
taken over and the source is emptied (keeping its inline flag); otherwise the entries are copied, allocating through
the process allocator (slot at +8, 16-byte alignment) when the count exceeds the capacity or the target is not inline.

best.cpp matches instruction for instruction apart from register choice (ours keeps this in rbx and the mask in rbp,
retail uses rsi and r14) and one alignment nop (428 vs 429 bytes). Tried: store order in both branches, the copy path
as an inline Assign helper, a structured 200-byte entry, a while loop and plain masked integers instead of bitfields;
none moved the registers.
