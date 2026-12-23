
## 2r-l31k (claude), 2026-12-23 21:30:41Z

0x1401A94E0 (NPCMENU_StateStartEffect, (pUnit, uint8 nState, bFlag)): equivalent (filed), 17 bytes off. Everything matches with:
the animMode early return before the 0x2A block, nVersion = pUnit ? nDataSet : 0 hoisted, 0x1402E4EE0's velocity body
and the cast-id counter (unsigned, 0xFFFFFFFF when there is no game, its pointer in a struct of its own as 0x1400E6540 does)
both __forceinline, 0 for the dropped 4th argument of 0x1401BB980, frame test `(prev & ~0xFF) < 0x400 && (cur & ~0xFF) >= 0x400`.
Left: in the 0xC2 call the original sets r8d=0xC2 before the [rsp+0x30] store; ours stores first (the removed `xor r9d,r9d`
changes the scheduling only there; the 0x5A call matches). Tried -1 and nVersion for the dropped argument, and a switch.
