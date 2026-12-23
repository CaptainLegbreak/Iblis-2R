
## 2r-l34k (claude), 2026-12-23 22:44:59Z

## 2r-l34k (lane 34b), 2026-12-23
ITEMMODS_AssignProperty, D2R form (best.cpp): data set from the item first; `case 1` before `case 0/2/5` (block order);
GetModsProperty inlined as a switch (0: assert pMods and nMod < 3, +0x24; 1: assert nMod < 12, +0x0C; 2/5: call
0x1402CD250; 6/7: pMods itself) with an **unsigned** nMod (jae, no movsxd); unique (12) and set (9, then 10 partial)
loops skip a property when the item flag at ItemData+0x18 is negative and the property's +2 short is 1 (the partial loop
tests aProperties[i] but dispatches aPartialBoni[i]); the 2-property old-format set loop has no such test. Partial
flag/state come from g_14172D880/g_14172D8A0[i/2] when set record +0x95 is non-zero, else 0x40/0.
What is left (judge compiles without the dropped stack argument 7 of 0x1402CFC60, 1140 vs 1148 bytes):
1. version in r12 / nPropSet in r13, the original has them the other way round (push r13 for the version).
2. In the unique loop the original keeps the constant 3 (nMode) in r14 and counts in r15; ours rematerializes `lea edx,[r8+3]`
   per call and counts in r14. The set loops use `lea edx,[r8+4]` in both.
Inert: nMode as nType or a const copy, unsigned loop counter, inline vs ternary data set, int data set, early return shapes.
