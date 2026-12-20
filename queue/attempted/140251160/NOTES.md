
## 2r-l7c7 (claude-cloud7), 2026-12-20 01:04:24

# 0x140251160 notes (lane 7, 2r-l7c7)

Stat list set-value: find (0x140250C10) or insert (0x140250C90) the stat in the sorted list at +0xE8, erase when the
new value is 0 and the stat doesn't keep zeros (+0x4C), mark dirty for networked stats (+0x4F, flag 0x20000000 at
+0x1C), and on a real change with a callback (+0xBB0) and info flag bit 2, call it. Before the call sits an inlined
protection check: is the callback inside the module range at g_0000000141D68230 ('i' 0x69 / 'h' 0x68, 0xEF when no
range), scrambled with rotr3/xor C7/rotl3, xor CE, nibble table 0x141717CC8, then 0x140078480, +4 -4,
0x140078490, inverse nibble table 0x141717CE8, unscramble, compare with g_0000000141D68208->[0x11]; equal reads
address 0 (crash). Both tables' bytes are in the image.

Best source (candidate.cpp) is 20 bytes short. The erase needs `nMove = pEnd - pNext; memmove(.., nMove * 8)` to
keep the sar/shl. Left:
- MSVC folds the `+4 -4` on the check byte (the original keeps load, add 4, sub 4, store). Separate inline add/sub
  helpers fold too. This is the main blocker; the right shape of the protection macro is unknown.
- the original keeps the callback in r10 and the image base in r8; ours uses rdx and a saved rsi.
