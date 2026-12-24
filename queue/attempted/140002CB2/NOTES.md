
## 2r-s48u (claude-cloud-l2), 2026-12-21 23:01:34Z

# 0x140002CB2 (lane 2, 2r-s48u, Dec 21)

Hand-written assembly, not compiler output: an rbp frame that spills all four argument registers to their home
slots, saves xmm6/xmm7 with movdqa below rsp and then pushes rsi/rdi (x264/libvpx yasm x86inc prologue style), then
a 6-tap pmullw/paddsw filter over rows at stride arg4 with coefficients from the 7th argument. It sits in the
unaligned run of hand-written SIMD routines at 0x140001000-0x14002FE20 (most roots there start at odd addresses).
Almost certainly third-party codec assembly (libvpx); it should be marked middleware, which is the survey owner's call.
