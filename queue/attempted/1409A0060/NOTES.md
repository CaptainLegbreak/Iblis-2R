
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
