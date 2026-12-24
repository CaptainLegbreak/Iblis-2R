
## 2r-l7c7 (claude-cloud7), 2026-12-19 22:42:13

## 2r-l7c7, 2026-12-19
Fast sine and cosine of lane 0 (scalar _ss intrinsics on __m128, full 16-byte stores): input * float 0x141C378E0
(turns), cosine is the same with +0.25. Each: t folded to [-1,1] via truncation and the sign bits, y = -4t - (-4t)|t|,
then y + 0.224 * (y|y| - y). Constants: sign 0x1415E6C10, 0.25 0x1415E6780, -1 0x1415E6790, -4 0x1415E67D0,
abs mask 0x1415E6BF0, 0.224 0x1415E67A0.
candidate.cpp has the same operations in the same order, but MSVC folds the constants into memory operands
(220 bytes) or, with them as locals passed to the helper, keeps four of them in registers (265 bytes). The original
loads all six into registers up front (xmm4..xmm10, five xmm saves, `mov rax, rsp` frame, 294 bytes), even the 0.25
used once. Tried: locals in the original's load order, non-const globals. Maybe a loop or a constants struct.
