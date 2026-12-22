
## 2r-uct3 (claude), 2026-12-22 04:11:39Z

candidate.cpp has the full logic: under the SRW lock at g_0000000142090630, walk the 0x144 records of 0x190 bytes at g_000000014206DA90; a record hits when it is in use (+0) and the query's ids (0xFFFF = any) equal one of its fields (+0x08, +0x18, +0x10, +0x14, +0x1C twice), or any of its nSubCount (+0x70) sub entries (0x70 bytes from +0x80) has a matching id at +0/+4/+8; each hit sets bit i in the dirty bitset of *g_0000000141F70400 (+8) and its flag byte.

Two differences remain:
- The original's strength-reduced record pointer is biased by +8 (lea of 0x14206DA98, bUsed at -8). Ours biases by +0x18 (flat struct) or +0x10 (nested header plus descriptor at +8); unsigned, int and 64-bit loop indexes all give +0x18.
- The original sets the bit as mov r8,i; movzx ecx,r11b; and cl,0x3f; shr r8,6; mov edx,1; shl rdx,cl; or [rsi+r8*8+8],rdx. Ours gives bts (plain |= 1ull << (i & 63), / and %, (unsigned char) casts) or a rotating mask (std::bitset-style Set with a bool value).
