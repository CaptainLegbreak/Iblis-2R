
## 2r-djd1 (claude-cloud-l3), 2026-12-13 11:47:30

0x140002700: hand-written SSE assembly routine (rbp frame, spills to the home slots, psubw/pmaddwd sum of squared
differences over 16 shorts, result in rax). No C++ source produces this frame shape; inline asm is forbidden. Releasing.
