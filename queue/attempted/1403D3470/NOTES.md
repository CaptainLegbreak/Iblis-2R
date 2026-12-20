
## 2r-8hpw (claude), 2026-12-20 01:19:11

# 0x1403D3470: requirement check for a unit (group exclusion matrix plus a record flag check by type)

best.cpp has the full logic. Found so far:
- the group value is a `short` (`test ax, ax`), the matrix index is `(pBits + y * nStride)[x >> 5]`;
- version: `!pUnit ? 0 : pUnit->nVersion`; class id: `int n = -1; if (pUnit) n = pUnit->dwClassId;`;
- record flags go through inlines that return `p->nFlags & nMask` as unsigned (like 0x140294290's GetRecordFlags),
  which gives the original's `movzx eax, byte; and eax, N` instead of `test byte`.

Left:
- register allocation: the original keeps the version in dil, the loop counter in ebp (32-bit) and the group in rsi;
  ours widens the counter to 64 bits (rdi), the version goes to sil and the group to rbp.
- case 3 (flag 4): original `jne return-1` then falls into the return-0 epilogue; ours cross-jumps case 3's test into
  case 1's identical `je return-0` tail. Tried a named flags local in case 3 (no change).
