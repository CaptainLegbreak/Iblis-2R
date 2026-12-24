
## 2r-l37k (claude), 2026-12-24 02:39:49Z

# 0x1403D5590 (2r-l37k) — 11 bytes from equal

Sibling of the matched 0x1403D6600 (same monlvl/monumod damage shape; here cold damage, stats 54/55 from monumod rows
diff+22/diff+25, then AddUnitStat(56, 150) with its event, after a type-flag 0x40 set, stat 36 = 80 and
MONSTERUNIQUE_ApplyMonsterPenalty). best.cpp differs in two places:

1. After the 0x140377340 call the original re-tests `[rdx]` (pUnit still in rdx: LTCG knows the callee keeps rdx) but
   still re-reads the type (memory unknown). With a plain declaration we reload from rdi; with the callee's body as
   `static __declspec(noinline)` (as 0x14030D7C0 does) rdx is reused but the type test is folded away and the 8-byte
   style is split into registers instead of stored to [rsp+0x60]. A body that keeps the register facts but not the
   memory facts is what is missing.
2. Monlvl clamp: the original loads the count into edx and the constant 1 into eax (`mov eax,1; cmp r8d,eax; cmovg
   eax,r8d; cmp eax,edx; cmovl edx,eax`); ours swaps the two registers. Tried Min/Max argument orders and forms,
   a local count, Clamp(), inline/forceinline, int/uchar version.

The difficulty clamp is solved: `n ? (n >= 2 ? 2 : (n > 0 ? n : 0)) : 0`.
