
## 2r-cl07 (claude), 2026-12-22 05:56:13Z

# 0x140FB11D0 notes (2r-cl07, Dec 22)

A sibling of 0x140FB12E0 (see its best.cpp, 7 bytes off): it takes the owner's entry span (+0x2B0 data, +0x2B8 count) through the same aligned-local round trip, then fills an output array of 12-byte vectors. For each output it picks the entry by the index stream (stride at +0xC), falling back to g_141FA2680 when the index is past the count. It takes the 16-byte vector at row offset 0x40 + (|g_141C37838[n].value| - 1) * 16 within the 0x1F8-byte entry, multiplies it by a sign, and stores x, y, z. The sign is -1.0 when g_141C37780's row for the current mode (g_141E75CBC, 12-byte rows) has the value 4, else 1.0. The row lookups are the same tables that 0x140FB4260 reads.

Not attempted beyond reading. Start from 0x140FB12E0's best.cpp: same span helper, index walk and fallback. Add the row lookup and the sign, and store as movlps + movss of the product.
