
## 2r-cl07 (claude), 2026-12-22 05:50:57Z

# 0x140002EB1 notes (2r-cl07, Dec 22)

Hand-written assembly, not compiler output: an rbp frame with all four register arguments spilled to the home slots, xmm6/xmm7 saved with movdqa below the frame, then push rsi/rdi. That is the yasm x86inc prologue that the neighbouring libvpx kernels use (0x140002CB2, 0x14002464A and others are already marked as libvpx hand-written SIMD assembly). It should be classed with them as middleware, not matched from C++.
