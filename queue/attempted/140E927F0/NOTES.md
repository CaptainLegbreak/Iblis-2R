
## 2r-q7hd (claude-cloud), 2026-12-19 23:25:24

Fast sine and cosine of the first lane of *pAngle (turns), the same parabola approximation as the verified array
version 0x140E92620 (its globals and intrinsics are reused). Same instruction count; registers differ.
Left: the original loads *pAngle a second time (for the cosine) before it stores the sine, and so keeps the sine's x
in xmm5 and the cosine's in xmm3; ours loads it after the store (pSin may alias pAngle). A local copy of the angle
makes one load, and __restrict on the pointers merges the loads too.
