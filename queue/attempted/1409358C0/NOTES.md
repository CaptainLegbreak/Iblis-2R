
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:30:59Z

# 0x1409358C0 (lane 2, 2r-s48u)
Unit condition: GetLink (vtable +0x50) -> owner (+8) must be active (+0x1B08); state +0x58 <= 2, mode +0x5C not 6/7,
kind +0x64 in 2..3; the owner's flags (+0x1AF0) pick base, base+1 or base+2 (base +0x104 of pLevels at +0x10),
clamped to [+0x108, +0x10C], or 0 with neither flag; true when it equals nWanted (+8).
Best 218 vs 232. The original keeps more of the source's shape: bActive loaded into eax (movzx/test), nWanted
read before the branches, the level-0 branch comparing nWanted with 0 directly, the comparison kept as a bool
(sete/test/mov al,1), and the "+1" block placed last. Ours folds these. Tried a shared clamp in an inline
SelectLevel, a HasFlag helper (gives the shr/test al,1 tests), an IsActive getter, an early nWanted, a bool local.
