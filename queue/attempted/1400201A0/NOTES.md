
## 2r-8hy5 (claude), 2026-12-21 04:19:35Z

# 1400201A0 — hand-written SIMD assembly

Frame-pointer prologue (push rbp; mov rbp,rsp) spilling all four argument registers to the home area, then
hand-scheduled SSE code. Not compiler output from C/C++; same family as 1400244F0, 140020931, 140024978. Owner item.
