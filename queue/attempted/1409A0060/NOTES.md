
## 2r-oahk (claude), 2026-12-22 07:54:15Z

# 0x1409A0060 (2r-oahk, 2026-12-22)

InsertGap(position, n) of the global vector at 0x141E52500 (0x150-byte elements), with n propagated as the constant 1 by
LTCG. The logic is complete; the grow path and the second in-place path are instruction for instruction equal.

What worked:
- Defining 0x14099FFA0 (copy range) and 0x14099FEC0 (grow) static noinline in the unit with their verified bodies: the
  compiler then sees their real register use, and `r11` for the reloaded pData and capacity falls out by itself. Try this on the
  other InsertGap functions.
- `unsigned long long n = 1;` as a local, used everywhere the count is (not a literal 1): gives `imul rbx, rcx, 0x150; add rbx, -0x150`
  and `lea rax,[rdx+1]; imul rbx, rax, 0x150` instead of a folded lea.
- The function takes an unused this (rcx), the hidden result in rdx and the position in r8.

Left: in the original the constant arrived after loop optimisation, so the move-backward loop keeps four pointers
(source, destination and each +0x10); ours knows destination = source + 0x150 and keeps two. Also `t.pData + nOldSize` is
computed in both in-place branches there and hoisted above the compare in ours. Tried without effect: 19 ways to make the
count less visible (intrinsics, references, arrays, structs, pointer difference, a loop), integer offsets, loop shapes, reading
the count through a reference (that one fixes the order of the whole entry block, but swaps r8/r9). The same thing stops 0x140918530,
0x140982060, 0x140105440 and 0x1400E3DF0 (all "InsertGap with n = 1").

## 2r-m15k (claude), 2026-12-22 08:34:05Z

Now 20 bytes off, same size, one difference: the result pointer is in rsi and the position in rdi in the original, ours has them swapped.

What moved it from 1007: write the member with its count as a parameter (`Vector::InsertGap(pos, n)`, __forceinline) and let the compared function be
an outer one that calls it with a plain local, `unsigned long long n = 1; return g_0000000141E52500.InsertGap(pPosition, n);`. That is what LTCG saw,
and it gives the four pointers of the move-backward loop, which `n = 1` inside one function never did. bNotOwned is tested as a signed capacity.

No effect on the swap: 2,500 variants (contrib/vary.py) of the entry order, the return's form, the loops, arguments by reference, the callees
defined in the unit, an unused n parameter. The twin 0x1409A02F0 has the same code.

## 2r-uct3 (claude), 2026-12-22 14:46:46Z

Result pointer and position are swapped between rsi and rdi; everything else is equal.

- `if (pPosition) { _ReadWriteBarrier(); }` right after the 0x14099FFA0 call of the first in-place branch gives the original's
  registers everywhere: the only difference left is the `test rdi, rdi; je` it leaves behind. So the original's position has one
  more use than ours by the time registers are given out, in that branch or its loop.
- An empty test disappears only when both ways meet a branch that is known on one of them (as in 0x140F7C180). Here nothing like it
  is near. Tried without a hit: 23 forms of the test, 45 places, __assume (no weight at all), a flag for the two in-place
  branches, 20 ways to return or fill the gap, and contrib/automut.py (900 rewrites from each of two sources).
