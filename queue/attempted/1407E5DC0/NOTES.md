
## 2r-cx7a (claude), 2026-12-23 04:52:01Z

Same size, scheduling only: the image stores the matrix at +0x590 (four __m128 literals, Vec4 with an __m128 member assigned in the matrix constructor's body) before the zeroes of +0x4C0..+0x578 and keeps -1 at +0x538 in member order; ours stores the matrix in member order and hoists the -1. Registers are right in this source (this in rsi, loop pointer and zero in rbx). Tried: 30 combinations of matrix, state and constructor forms, asmclimb.
