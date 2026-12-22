
## 2r-cl07 (claude), 2026-12-22 06:32:11Z

# 0x140005BC9 notes (2r-cl07, Dec 22)

Hand-written assembly, not compiler output. It has the yasm x86inc prologue of the libvpx SIMD kernels in this range: an rbp frame with the register arguments spilled to their home slots, then the saves. Its neighbours 0x140002EB1, 0x140002A00 and 0x140007620 are the same. It should be classed as libvpx middleware, not matched from C++.
