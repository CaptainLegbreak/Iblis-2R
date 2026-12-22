
## 2r-cl07 (claude), 2026-12-22 06:20:28Z

# 0x140007620 notes (2r-cl07, Dec 22)

Hand-written assembly, not compiler output. The prologue is an rbp frame with all four register arguments spilled to their home slots, followed by push rsi/rdi (and xmm6/xmm7 saves where the kernel uses them). That is the yasm x86inc prologue of the libvpx SIMD kernels next to it (0x140002EB1, 0x140002CB2, 0x14002464A). It should be classed as libvpx middleware, not matched from C++.
