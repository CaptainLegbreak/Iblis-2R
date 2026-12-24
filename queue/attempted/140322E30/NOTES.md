
## 2r-l33k (claude), 2026-12-24 08:04:22Z

# 0x140322E30 (2r-l33k, 2026-12-24): 605 of 608 bytes, 29 differing lines, all from two register choices

The body is right: every constant, block and store order agrees. What the source had to be:

- `case 0:` written next to `default:` gives the image's `test r9b, r9b / je default` in front of the `sub ecx, 1` chain.
- Act 1 (case 1): both arms roll with the high seed word stored first and the low word read back (`return pSeed->nLowSeed`); that
  keeps the stores in the arms.
- Act 2 (case 2): one roll before the level test, used by both arms (`nRoll & 3`, `nRoll & 1`).
- Default: `const int nIndex = roll % 13` for the `movsxd`.
- `if (nObjectId == 0x173) nId = nObjectId;`, not `= 0x173`: the parameter goes on to a call, so no register is saved in its home slot
  and all five are pushed.

What is left: the image loads the fifth argument (nY) into r14d at the entry, ours reads it at the call; and the image has the seed
pointer in rdx with a copy in r8 (act 2 uses rdx, the others r8), ours has r8 only (so act in dl, level in r9d instead of r9b, r10d).
The second probably follows from the first. Tried without effect for nY: ParamHold, a copy, a reference, a coordinate struct or an
info struct by value and by const&, the choice as an inlined argument of the spawn, a spawn call per case, checked narrowing casts.
