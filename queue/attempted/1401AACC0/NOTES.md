
## 2r-s48u (claude-cloud-l2), 2026-12-20 01:18:18

# 0x1401AACC0 (run table callbacks for a monster's nine values)

candidate.cpp is the same length; 15 bytes differ only in register choice: the original keeps the unit in rdi, the flag in esi and the monster data in rdx; ours uses rsi, edi and rcx.

Settled: the getters are written `p == nullptr ? nullptr : &p->nValues[0]` (gives `mov r14d,ebx; lea rax; cmovne`) and `p == nullptr ? 0 : (p->nFlags1A >> 3) & 1` (gives the original branch order); values at monster data +0x20 (9 bytes), flag bit 3 of +0x1A; table g_14171EE88 of 0x28-byte rows with the callback first, called (unit, value, flag); 64-bit loop counter to 9.

Tried without effect on the swap: local copies of the monster data pointer and of the unit, unsigned flag, `& 8 != 0`, the callback into a local (longer), split null/type tests, int counter; moving the type test into the getter is much shorter (140).
