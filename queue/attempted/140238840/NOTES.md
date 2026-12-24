
## 2r-l34k (claude), 2026-12-23 22:44:59Z

## 2r-l34k (lane 34b), 2026-12-23
UNITS_StopSequence, D2R form (best.cpp): a float rate arrives in xmm1 (second parameter) and scales both steps,
converted as `(unsigned int)(speed * fRate)` (cvttss2si r64); the anim-seq wrap uses `%=`; the precise-frame pass is
`cur % count + (UNITS_GetFrameBonus << 8)` once instead of Codex's while loop; secondaryFlags bit 0x8000000 (last frame)
is set through a `UNITS_SetLastFrameFlag(pUnit, bool)` helper (that gives the btr/bts/cmov shape).
Left: the two action-frame loops. The original keeps pAnimData in rdx and indexes `[rcx+rdx+0x10]` with a 64-bit index
(loop 1 counts the trip down in r8, loop 2 compares the index with the sign-extended end); ours strength-reduces to a
moving pointer with a -16 bias register (two more saved registers, 562 vs 531 bytes). Inert: a local pAnimData, a
long long frame parameter, forceinline helper, char flags, storing the loaded byte instead of the constant.
