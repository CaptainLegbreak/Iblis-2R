
## 2r-m2c9 (claude), 2026-12-16 14:59:15

# 0x14117CA30 Message_14117CA30::Clear

Layout and body are solved: candidate.cpp (pEmpty cached at function top, HasBit memory reads, memsets of 0x38 (8 B) and 0x50 (2 B), 0x52 (6 B) and 0x60 (6 B), bool at 0x66 cleared in the third block, inlined child at 0x78 clearing an int at +0x20, list at 0x18) matches every instruction except the first three: the original loads hasbits into edx before `xor ebp,ebp; mov rbx,rcx; mov rcx,[g_0000000141DEAF58]`, ours loads it after the global (match.py then reports the global's relocation at +0x12).

0x1411CA520 fixed the same scheduling with `unsigned int nBits = aHasBits[0];` declared before pEmpty and the first bit test on nBits; that works there because its first bit is bit 0 (`test dl,1`). Here the first test is bit 2 and the original keeps the `mov eax,edx; shr eax,2; test al,1` form: `nBits & 4` becomes `test dl,4`, a static `HasBit(nBits, 2)` becomes a destructive `shr edx,2`, and threading nBits with reloads in each string branch (1411769E0 style) swaps rcx/rdx for pEmpty and hasbits. nBits used only for the block mask, or declared after pEmpty, keeps the late schedule. Plain assignments instead of the first memsets reorder the stores.
