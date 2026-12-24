
## 2r-8hpw (claude), 2026-12-21 22:47:31Z

# 0x140E5B4A0: three-pass radix sort of 8-byte items by their low 32 bits

(begin, end, temp): count = (unsigned)(end - begin); returns at 0. A 64-byte aligned histogram cleared with
memset(0x5600): two 11-bit tables at 0 and 0x2300 (stride 0x8C0 dwords, 0x800 used) and a 10-bit table at 0x4600.
Count pass, exclusive prefix sums (each table restarts at 0), then scatter begin->temp (bits 0-10),
temp->begin (bits 11-21), begin->temp (bits 22-31).

best.cpp matches everything except the prefix sums: the original unrolls each scan loop by 4 (pointer += 0x10,
counter 0x200 / 0x100), ours by 2 (or not at all). The two 11-bit scans need the outer pass loop with a
pointer `&aLow[0][nPass * 0x8C0]` (matches the original's imul 0x8C0); writing aLow[nPass][i] unrolls both passes.

Tried for the unroll factor: int / unsigned / u64 index, pointer loops (no unroll), `!=` bound, a PrefixSum helper
called three times, a nNext temporary. None gave the 4x unroll.
