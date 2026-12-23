
## 2r-l32k (claude), 2026-12-23 22:00:36Z

# 0x14016BCB0 item use / belt message (chat 2r-l32k)

best.cpp is 19 bytes away (match.py after the dropped-argument removal). What made it close:
- the bodies of 0x140167010, 0x14016E920 and 0x1401678B0 in the unit as `static __declspec(noinline)` (LTCG keeps
  r10/r11 across them: the target id and the -1 of the item id live there), as 0x14016B260 does;
- `DroppedBuffer` stand-in (frame 0x40 with the found slot at [rsp+0x30]);
- the item id as `inline int GetUnitId(Unit* p) { int n = -1; if (p) n = p->nId; return n; }`;
- the target id as `(sub_16CC00(pTarget) || nAction == 4) ? GetSelectedTargetId() : -1`, the helper returning -1 itself;
- 0x140149270's action argument as int.
Left: (1) the optional's assignment after 0x140287520: image `mov eax,[found]; cmp has,0; mov [slot],eax; jne L; mov has,1;
L: cmp has,0`. Ours either threads the second has-check (jne past it) or orders store/cmp the other way. Tried
`tSlot = n` (scalar: copies a whole optional), emplace, has_value() if/else both orders, a const copy, unsigned found slot,
a cast. (2) In the belt branch the image reloads the slot for the call after the range check and grid read; ours before
the range check.
