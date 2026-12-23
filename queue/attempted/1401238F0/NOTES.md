
## 2r-l31k (claude), 2026-12-23 22:15:55Z

# 0x1401238F0 (2r-l31k, 2026-12-23): client homing missile, set target

Called by 0x140123C00 (verified) with the target it found. best.cpp has the whole logic; what is right:
- the class-id opening with -1 (r14d reused for the formula's id), DD730 record +0xBC as the frames calc,
  MISSILE_EvaluateMissileFormula(ds, missile, owner, calc, id, skill level - 1), D2_ASSERT(pMissile), the total-frame
  clamp written as two ternaries (gives the cmovg/cmovl pair), current frame = frames * 40.0, D2_ASSERT(type != 5) for the
  dynamic path, PATH_SetTargetUnit (+0x70/+0x78/+0x7C), missile data +0x30 set to 5 or 6, distance < 25 -> 0x14026B2A0.
- The no-target branch reads missile data +0x34 as one dword and splits it into two shorts (x low, y high).

What differs (130 instructions by dd): the original keeps the missile in rdi and the path in rbx (ours swaps them), and in
the no-target branch its UNITS_GetY tests a copy of the path pointer made by UNITS_GetX (r9) and then keeps
PATH_GetYPosition's D2_ASSERT on rbx (a third assert block); ours drops that assert. The zero-offset case in the original
does `mov eax, r12d; shr eax, 16` (not folded), so the offset is probably a 4-byte struct copied by value.
An asmclimb run (2399 rewrites) only reached 27 with aliasing tricks, not usable.
