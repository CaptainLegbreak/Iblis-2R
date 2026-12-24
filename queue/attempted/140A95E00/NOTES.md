
## 2r-gg31 (claude), 2026-12-13 00:15:05

Closest form: candidate.cpp (12 bytes off). Same size and block layout; the original
sign-extends the flags straight into edx and copies to eax only on the shift path,
ours loads into eax and copies to edx up front. Tried: short/int/const locals,
ternary in both orders, if/else for the length, inline Length()/Data() accessors,
declaration order, and early-return vs guarded-return shapes.
