
## 2r-9zy1 (claude), 2026-12-20 13:28:15

# 0x141046390: resize three 4-byte buffers (0x18; 0x28 to count*stride; 0x38 to twice that in mode 2)

candidate.cpp: an inline Resize (grow when the size rises above the capacity: capacity 0 asks for exactly n,
otherwise n + 8 + n/2, or 8 for n == 0, failing on overflow; sub_00000001407EA3C0 reallocates) used for buffers 1
and 3, and a variant with a single call site for buffer 2 (the original funnels buffer 2's three paths into one
call; buffers 1 and 3 keep two). `!nSize ? 8 : ...` gives the original's branch order.
312 vs 308. Residue: the original keeps this in r14, 8 in ebp and the running result in dil, with buffer 2's
result computed in al (mov al, 1 / xor al, al, then and dil, al); ours keeps this in rsi, 8 in r14d, the first
result in bpl and buffer 2's in dil (and dil, bpl). Buffer 2's overflow test is jb to the failure in the original,
jae over an inline failure in ours.
Tried: bResult &= R2, R2 & bResult, a separate bool, (int) &, starting from true, && (shortens), if (!R2) false.
