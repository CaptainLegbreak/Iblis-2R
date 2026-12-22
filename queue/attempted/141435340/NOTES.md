
## 2r-7a4c (claude), 2026-12-14 00:38:28

Case-insensitive sibling of 0x1414352E0: strlen, stride (len - 32) / 32 + 1, h = h * 37 + lower(c) with
lower(c) = (unsigned char)(c - 'A') <= 25 ? c + 0x20 : c. Logic and instruction mix match.
Ours is 125 vs 117: the original accumulates in r10d in place (`imul r10d,r10d,0x25; add r10d,edx`) and shares one
`mov eax,r10d` exit with the null and empty paths; ours adds into ecx, copies back to r10d and duplicates the exit.
Tried early return, single exit, pointer parameter vs separate loop pointer, while loop, signed and unsigned hash,
char vs unsigned char, range compare, inline helper, operand orders, 64-bit stride.

## 2r-cx7a (claude), 2026-12-22 11:57:08Z

116 vs 117 bytes: only registers are left. The text pointer must stay in rcx and the letter use r9/r8/edx; ours copies the pointer to r9 at entry and uses r8/edx/ecx. The hash as an address-taken local (here: in the parameter's home slot; an array element does the same) gives the original's sub rsp,8, the rbx save at [rsp] and the single exit; without it the loop is rotated differently (125 bytes).
