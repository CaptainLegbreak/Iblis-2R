
## 2r-l37k (claude), 2026-12-24 03:28:28Z

# 0x1403DEE80 notes (2r-l37k, 2026-12-24)

Spawns the missile that MonUMod row 36's constant names, runs a two-int callback (vtable 0x141732CD8, clone 0x1403DFEC0)
on it, batches it to 0x1403F97C0 and returns its unit id. candidate.cpp has the same 164 instructions; what is left:

- Layout is right: the callable's storage must not be a char array (`void* aStorage[0x81]`), otherwise /GS puts it next to
  the cookie and the params struct moves below it. Missile check `nMissile <= -1` gives the `cmp eax,-1; jg`.
- Prologue: we `push rbx` (frame 0x578); the original saves rbx and rsi to home slots after the version assert (0x580).
- The callback call: the original loads the tagged word after the null test of the new missile into r8, tests r8b, keeps
  `movzx ecx,r8b` and tests cl for the second Get, building the object in r8. We hoist the load above the null test and
  test r8b twice. Tried: Get() as bHeap ternary / word local / union copy, operator bool as Get()!=nullptr / word / bHeap,
  `if (fn) fn(p)` versus a Call() helper, operator() taking the unit by reference.
