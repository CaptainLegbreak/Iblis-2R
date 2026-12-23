
## 2r-l31k (claude), 2026-12-23 22:23:31Z

# 0x1401307E0 MISSILE_CltDoCommon (2r-l31k, 2026-12-23)

Iblis-Codex's MISSILE_CltDoCommon (D2Client/UNIT/Missile.cpp) reshaped for D2R: the step is a float (xmm1), the hit and
frame countdown are gone, and it ends with D2_ASSERT(pMissile), the dynamic path (assert type != 5) and, when path +0xA0
is set, 0x14028D5F0(pMissile, fStep, true, 0). Animation advance as in 93847: UNITS_AdvanceAndClampAnimation (0x14027FB30,
called), UNITS_AdvanceAndWrapAnimation (93847's 0x14034D6B0 body, inlined, start = Missiles.txt +0x1A9, end = +0x1AA) and a
plain looped advance (`cur % frameCount`) inlined twice.

best.cpp has the right structure (three inlined copies; both inline helpers must be `__forceinline`, or the two loop
copies merge into one call). What is left (42 instructions by an instruction diff): the record is in rsi and the current
frame in ebp where the original has them the other way round, and small scheduling inside the wrap/loop copies (the
original shifts start/end after the add; `lea r8d, [rax+rdx]` operand order). asmclimb (2500 rewrites) found nothing more.
