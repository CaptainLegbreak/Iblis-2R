
## 2r-8osc (claude), 2026-12-23 18:49:30Z

CelDrawRle from Codex's FastCmp.cpp without the asserts. CelSkipRleLines, LightShift, Light, Shift, Copy and CopyClipped are inlined; Shift, ShiftClipped and the ShiftBlend pair are functions of their own
that the linker folded onto their Light twins, so they are declared twice. The slow path's clip is max(0, ..), max(0, ..), a cap at the run and `n <= 0 ? 0 : n`.
In the original CopyClipped's running x is the caller's start x (r14). Passing it by reference makes everything worse.
