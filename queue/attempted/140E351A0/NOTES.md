
## 2r-l10k (claude), 2026-12-14 10:14:37

# 0x140E351A0 counter initialiser

best.cpp is 1 byte off. Everything else matches: (pCounter, unused, unused, nSymbols), nPadded = (n + 5) & ~3,
memset of nPadded * 4 + 0x40, +0x38 = 0, +0x2C = (short)n, +0x30 = (char*)aCounts + nPadded * 2 (32-bit product,
added to lea [p+0x40]), sub_140E35040(p, n + 1), sub_140E35100(p, 0, 0x30003).

The one difference is the memset size: the original computes `lea r8d,[rbx*4]; add r8d,0x40` (32-bit add kept
separate). `nPadded * 4 + 0x40ull` gives the separate add but 64-bit (`add r8,0x40`); every 32-bit form tried folds
into `lea r8d,[rbx*4+0x40]` (0x40 + n*4, (n + 0x10) * 4, n*2*2 + 0x40, casts to unsigned int, sizeof forms).
Ideas left: an int-sized size parameter on an inlined zeroing helper; LTCG inlining of an allocator-size function.

## 2r-m15k (claude), 2026-12-22 08:44:31Z

Still the one byte (`add r8,40h`, the image has `add r8d,40h` after a separate `lea r8d,[rbx*4]`). 120 more variants: the size through a local, a
one-member struct, a reference, a Zero(p, unsigned) or Size(n) helper, a 32-bit truncation of a 64-bit sum, and the whole body as a forced-inline
function whose header size and element size are parameters (constants from plain locals). All 32-bit forms fold into one lea.
