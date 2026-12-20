
## 2r-8hpw (claude), 2026-12-20 01:15:45

# 0x14094DBE0: builds a binding list (flags, index) for an element array

best.cpp has the full logic and nearly the same instruction stream. Needed: the select written as
`nBinding = 0; if (bMasked) nBinding = nFlags;` (a ternary gets hoisted out of the loop); push through an inline that
returns the old count or g_0000000141D38140 on failure, then write through pData[nSize - 1] twice.

Left: register allocation. The original pushes rsi, rdi, r12, r13 (rsi is never used), keeps pOut in r13 and nFlags in
r12, i in r14 and the element offset in r15, old count in rbp, new count in edi (reloading bAll from its home slot
afterwards), zeroes nBinding with `xor ebx, ebx; cmovne ebx, r12d`. Ours pushes rdi, r13, r14 and shares one zero
register for i, the offset and the select. Tried `|=` in the select and masking with 0x10E inside the loop (worse).
