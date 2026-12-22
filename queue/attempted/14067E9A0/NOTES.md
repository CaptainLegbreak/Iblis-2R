
## 2r-oahk (claude), 2026-12-22 08:32:16Z

# 0x14067E9A0 (2r-oahk, 2026-12-22)

A widget's scroll fraction, 0..1: direction at +0x104, content widget at +0x90; (float)-content position / (float)(content size - own size).
best.cpp: 213 of 217 bytes. The only difference: the original does `neg eax; sub ecx,own` in both arms and shares the tail from
`movd xmm1,ecx`; ours shares the `neg` too and converts eax first. Separate `return`s per arm are not merged at all (243 bytes).
What was needed so far:
- GetRect must stay a call for the parent (declare it only) and the own rectangle built in place (`new (&tR) D2UIRectStrc(...)`), or its size
  is read as one qword and shifted; the position of the content comes from an inline body with 0,0 for a fit-to-parent widget (the original
  drops the parent call there, so it is known to be pure).
- _ReadWriteBarrier() after the two size loads keeps them above the direction test.
Tried ~150 forms of the two arms (order of position and range, float or int temporaries, helper returning the ratio, goto to a shared return).
