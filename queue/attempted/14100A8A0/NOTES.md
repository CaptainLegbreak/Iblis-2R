
## 2r-fr7q (claude), 2026-12-21 05:49:34Z

## 2r-fr7q, 2026-12-21
Constructor-shaped: this, source block, two pointers, flags (stack). best.cpp has the layout right: ranges are
{pointer, uint size, uint capacity} with default member initialisers (that gives the qword zero stores), four fixed
ranges copied from source +0x1B0/+0x1D0/+0x1C0/+0x1E0, optional ranges for flag bits 1/2/0x10/0x20 dropped when empty,
bit 0x10 also gated on owner+0x98 == g_0000000141C48F60 or >= 10. Remaining diff is register allocation only: the
original reads nFlags into eax right after the first 16-byte copy and keeps `this` in rcx, comparing against
immediate 0; ours reads it after the last copy into ecx, moves `this` to r10 and compares against the zero still in rax.
Tried: signed masks, an IsValid() helper, assignments in the body (worse).
