
## 2r-cl07 (claude), 2026-12-22 06:58:14Z

# 0x1400023FD notes (2r-cl07, Dec 22)

Hand-written assembly, not compiler output. It has the yasm x86inc prologue of the libvpx SIMD kernels in this range (push rbp; mov rbp,rsp; the register arguments spilled to their home slots, then the saves), like its neighbours 0x140002A00, 0x140002EB1, 0x140005BC9 and 0x140007620. It should be classed as libvpx middleware, not matched from C++.
