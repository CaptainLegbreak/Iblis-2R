
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:01:40Z

# 0x14001EA20 (lane 2, 2r-s48u, Dec 21)

Hand-written SIMD assembly, not compiler output: no prologue, xmm6/xmm7 saved with movaps into the caller's home
area ([rsp+8], [rsp+0x18], which MSVC never does), a negative-index loop (`neg r8`) computing sum of squared
differences and sum of squares of 16-bit samples with pmaddwd and 64-bit accumulation. This is libvpx's
block-error kind of routine (vp9_block_error / highbd variant) from its yasm sources. Third-party; should be marked
middleware (survey owner's call).
