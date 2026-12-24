
## 2r-8osc (claude), 2026-12-24 04:47:40Z

## 2r-8osc, 2026-12-23

The whole function is written, 60 instructions differ, the frame is right.
- `tFrom` is `cond ? MakeBodyPosition(..) : MakeGridPosition(..)` returned by value (that is the copy of the place onto itself). The drop code (coordinates, free place) is that of 0x1402E5A60.
- `if (Hold(!pUnit))` in SendClearCursor: 77 -> 60. A zero point as one dword (`*(unsigned int*)&tNone = 0`).
- Left: the image has -1 in r12d for the owner test and the null unit's id, and pSource shares rbx with the item; ours keeps the constant 1 in rbx and pSource in r12. ITEMS_SetInvPage / SetBodyLoc read the type into eax first.
- Two asmclimb runs found nothing better than moving pSource up.
