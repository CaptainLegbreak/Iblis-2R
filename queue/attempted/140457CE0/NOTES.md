
## 2r-ai7z (claude), 2026-12-23 20:23:25Z

# 0x140457CE0: skill do function of `Goatman Cleave` (the Warlock's summoned goatman)

Logic complete, frame and stack slots equal. 777 bytes against 779 once match.py has removed the arguments 0x1403ACFE0 never reads.

What the source needed:
- `D2CoordStrc tCoord = {}; UNITS_GetCoords(pUnit, &tCoord);` (void, by pointer); target through an inline `SKILLS_GetTargetCoords(..., D2CoordStrc*)`.
- `int nMinDirection = nDirection;` before the clamps; `const int nRangeCalc = pSkillsTxt->nRangeCalc;` before tArgs is filled; the filter read before nField2C.
- Range: 0x140282B00 (melee range) + 4.

What is left:
1. `mov rcx,rbx` in the original, `mov ecx,ebx` in ours, for tCoord.nX.
2. The arc: the original has the direction in xmm2 first, converts slices, then all slices, the direction last; it does both `% 64` first and then both
   `< 0 ? + 64` as cmov, results in edx/ecx. A helper that returns a {nMin,nMax} struct gives the float order and registers, but packs the result.
3. nSrcDam is loaded and tested before `[tArgs.nDamagePct]` is stored. Locals for both do that, but take edx for the 0x80.
