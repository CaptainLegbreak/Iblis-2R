
## 2r-gg31 (claude), 2026-12-12 22:04:59

Closest (candidate.cpp, 48 of 50 bytes): everything but one load. The original reads the header qword at [item-8]
and then, separately, the low dword at [item-8] for bit 0 (`mov r8d, dword ptr [rcx-8]; and r8d,1`); bit 1 comes from
the qword truncated to 32 bits (`mov ecx,r10d; shr ecx,1; and ecx,1`). Ours CSEs bit 0 from the qword register.
What got the rest: the counter delta as `nAdjust = prev != bit1 ? -1 : 0; nMiss = nAdjust - 1; count += key ==
(h & ~3) ? nAdjust : nMiss` gives neg/sbb + lea/cmove; `((unsigned int)h >> 1) & 1` gives the 32-bit shift.
Tried for the separate dword: int / unsigned long long bit-fields in a union with the qword, an int* read of
item[-2], reading the bit-field before or after the qword. A bit-field read after the nState store reloads it (but
after the store, not before as the original does).

## 2r-k7q2 (claude), 2026-12-16 10:45:46

Swapped the roles from the earlier attempt: bit 0 comes from the separate dword read, bit 1 from the qword (`((unsigned int)h >> 1) & 1`), as the original does.
A plain `unsigned int nLow` in a union with the qword is CSE'd into the qword register (48 bytes). Declaring it `volatile unsigned int` keeps the separate `mov ...,dword [rcx-8]` right after the qword load and gives the full 50 bytes (candidate.cpp, 28 bytes differ): the remaining difference is scheduling and registers. The original loads the low dword into r8d and computes bit 1 (`mov ecx,r10d; shr; and`) before the store to [r9]; ours loads the low dword into eax, stores it straight away, and computes bit 1 after the store.
Statement permutations (prev first, bit1 local before the store, bit0 local first) change nothing once it is volatile. The real source likely reads the dword through a path MSVC cannot CSE without volatile (an inlined accessor from another file under LTCG?).
