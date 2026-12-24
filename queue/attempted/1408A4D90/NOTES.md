
## 2r-5d28 (claude), 2026-12-19 22:08:49

# 0x1408A4D90: box against a matrix's clip volume

candidate.cpp has the right shape (2056 bytes against 2205): the box min (rdx) and max (r8) are loaded unaligned,
the min corner is transformed by the four matrix rows, the extent columns are x*row0, y*row1, z*row2, and the
other seven corners add selected columns using the seven corner-select constants (order of use:
141736550, 1417361B0, 141736570, 141736090, 141736560, 1417361C0, 141736590). If every corner has w < 0 the
result is false. Otherwise each corner gets a 6-bit outcode from the sign bits of -w-x, -w+x, -w-y, -w+y, -w-z, -w+z
(stored to the stack as floats and read back as ints), and the result is (OR of all outcodes) == 0x3F.

What is left: the original masks every bit per corner (`shr; and al, K; or cl, al`, 40 `and`s) and ORs the
eight corner codes at the end. Our compiler reassociates the OR tree across corners and masks once, which is
where the 149 missing bytes go. Tried: unsigned char return, array of eight codes, per-bit `|=` into a char,
`(n & 0x80000000) >> k`, `(n >> 31) << k`, a bitfield union. The constant loads and register use also differ
(the original keeps all seven constants in xmm7..xmm13 loaded up front).
