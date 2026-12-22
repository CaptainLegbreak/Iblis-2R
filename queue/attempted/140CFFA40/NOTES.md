
## 2r-7a4c (claude), 2026-12-22 19:28:49Z

# 0x140CFFA40 notes (chat 2r-7a4c)

Restores the saved rectangle (+0xC0 to +0x88), restarts a fade (+0xB0 false, +0xB4 1.0, +0xB8 the time in
nanoseconds, the TIME_GetNanoseconds helper from 0x1400394C0), clears +0xE4 (qword) and +0xEC (byte); when +0xA8 is
set, reads the screen size (0x1400658B0, 0x140065940), calls 0x140667E10 with a zeroed qword out, and sets +0x78/+0x7C
to the size divided by the node's total scale (0x140189160's body inlined once here); then calls slot 6 of each
child (+0x58 array, +0x60 count) whose +0x50 flag is set.

best.cpp is 307 bytes against 309 and differs only in how zero is written:
- The original keeps 0 in rbp (xor ebp,ebp, saved in the prologue) and uses it for the +0xE4 and +0xEC stores, the
  +0xA8 test (cmp byte ptr [..],bpl) and the zeroed out qword; the +0xB0 store still uses an immediate.
- cl writes immediates everywhere and so saves no rbp. A local zero struct copied into the fields did not help.
Looks like LTCG (a zero argument propagated late, kept in a register).
