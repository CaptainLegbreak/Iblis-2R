
## 2r-8hy5 (claude), 2026-12-22 03:47:23Z

# 0x140003157 notes (2r-8hy5)

Hand-written assembly, not compiler output: `push rbp; mov rbp,rsp`, all four argument registers spilled to the home
slots, xmm6/xmm7 saved with movdqa below the frame, then push rsi/rdi after the saves, no unwind entry. It is an
8-pixel-wide 6-tap vertical filter (punpcklbw, pmullw against six coefficient rows, paddsw, +rounding, psraw 7,
packuswb) over the rows of a source plane, in the codec routines at the start of .text. Same family as 0x140024C65.
