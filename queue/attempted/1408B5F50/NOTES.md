
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:08:02

## 2r-l7c7, 2026-12-19
Easing blend: bool(float* pOut, float fFrom, float fTo, float t, unsigned char nCurve). 0 linear
`(1 - t) * fFrom + fTo * t`; 1 cubic in t^3; 2 cubic out (t-1)^3 + 1; 3 in-out: t < 0.5 ? t*4*t*t :
u = t+t-2, u*0.5*u*u + 1; others return false. Curves 1-3 write `(1 - e) * fFrom + e * fTo`. Constants 4.0 and 2.0
are at 0x141735B4C / 0x141735A60 (unlabelled in the brief, plain literals).
candidate.cpp (a write and `return true` per case, blend as an inline helper) gets 1.0 loaded per case like the
original and the compiler merges tails, but its registers differ per case (ease in xmm1 for curves 1 and 2, xmm0 for
3; the original always xmm0, with 1.0 in xmm1), so the tails don't merge as far (248 bytes vs 203). Curve 2's
`t - 1.0f` also compiles to `addss xmm3, [-1.0]` where the original subtracts the loaded 1.0 register.
A shared tail after the switch (ease variable + break) hoists 1.0 to the function entry instead (191 bytes).
Tried: no default / default first / goto to a shared tail.
