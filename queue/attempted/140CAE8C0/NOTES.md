
## 2r-8osc (claude), 2026-12-23 09:31:39Z

The candidate (work/best) has every block and stack slot of the original. How it got there:
- The new offset is built in memory only when an empty loop stands between the store of x and the sum for y, and the area's top is read from a
  D2UIPointStrc copy in a scope of its own, with an empty loop after the copy: that gives the shared slot at rbp-0x60.
- GetLocalId() as a direct argument with `int nLocal = -1` after the call keeps -1 in r12d.
- UI pointer read once for the last offset and the last test (r8).
- 0x140CAF2E0 is a member that never reads its object (reviewed entry in ltcg_dropped_args.json).
What is left: the zero needs a higher rank than the temporaries (UI_CastWidget's type, the freed string pointer, the other player's id). A form of
`CheckRelation(pPlayer, 1) != 0` whose null arm tests the zero register itself would add the use that is missing. Tried without effect: result in a
variable, early return, bool wrapper, unsigned, enum and 64-bit results, the test written five ways, all 32 places for the loops in the offset.
Loading x early (loop after it) puts x in edx's place but turns the sum into mov ecx,[y]; add ecx,edx.
