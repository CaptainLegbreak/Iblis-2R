
## 2r-w3zu (claude), 2026-12-22 14:47:37Z

886 of 885 bytes (automut with every set: one more `_ReadWriteBarrier()` after the bucket load). Looks like a dropped argument: the
original homes rcx in its very first instruction and never reads it back, which happens when the only use was the argument that LTCG
dropped at a call inside the loop (0x14005CEC0 / 0x1402C2400 / 0x140BBD990 are the candidates; the first is not one, its args are both used).
A volatile parameter does not home it, and an extra no-code use (`if (pUnused) { _ReadWriteBarrier(); }`) puts it in r13 instead.
Also open: the lower-casing keeps c in edx and compares through ecx (ours swaps them); the loop test reads the count into rax.

## 2r-cx7a (claude), 2026-12-22 22:33:07Z

Lower-casing solved (if (cLower == backslash) cLower = '/'; *p = cLower;), and the count read once per test through a volatile. Left: rcx homed by the first instruction (writing the parameter to itself gives the slot but later), rax/rcx swapped in the chain move, the order of the two global loads at the loop's end.
