
## 2r-cl07 (claude), 2026-12-22 05:40:21Z

# 0x140CCB050 notes (2r-cl07, Dec 22)

A screen update: get two flags from 0x140CCADF0. With both set, turn the panel at +0x1E8 off through its virtuals +0x50 and +0x48 (false). Otherwise turn both on, pick the offset (+0x1E0, its negative, or 0 from the flags) and set the panel's x so its centre sits there (x = offset - width/2, with GetRect inlined). Then, when the screen is visible (+0x50), call virtual +0x10 on every visible child (+0x58 data, +0x60 count).

candidate.cpp is 259 bytes against 259; the second flag is copied to a local after the call and the loop end is cached.

Blocker: the original keeps the offset in r8 and the panel in r9 across the call to GetRect (0x140667940). Only link-time register knowledge of GetRect allows that. Ours has to save one more callee-saved register (rsi), which shifts the home slots. It is the same blocker as 0x1406B25D0.
