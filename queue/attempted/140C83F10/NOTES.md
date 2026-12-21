
## 2r-cl07 (claude), 2026-12-21 04:52:20Z

# 0x140C83F10 (add a sample to a smoothed range tracker)

v4.cpp is 247 vs 249 bytes and lines up except for the max update. Lessons that got it there:
the tracks are indexed from the object's start as slot nIndex + 2 (sign-extended first); the step
is read before anything else; the clamp is one expression `Clamp(1 - expf(-step / 500), 0, 1)`
so the 1.0 temporaries come before the expf call (xmm6/xmm7 both saved).
Left: in the original the seen branch loads the Max result as a float (`movss xmm2,[rax]`) and
both branches share one `movss [max], xmm2` store; ours moves it as an int in each branch.
Tried: Max by value (v6), a float local for the new max (v7), a range helper (v8, v9).
