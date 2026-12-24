
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:27:19Z

# 0x14077AF80 (lane 2, 2r-s48u)
TSC read-overhead calibration: QueryPerformanceFrequency (fails -> false), then for mode 0 and 1 (cpuid before
each rdtsc in mode 1) the smallest of 256 deltas, capped at 150 / 500, into g_141CFAEF0[mode]. The running minimum
starts at 0 once, before both modes (so it stays 0; a bug in the source, kept). Start/stop are volatile.
Code matches; 228 vs 231 bytes, only frame layout: the original keeps the frequency in its own frame (rsp+0x20,
frame 0x58) and the two volatile tick reads in the r8/r9 home slots; ours puts the frequency in a home slot
(frame 0x48). Declaring the volatiles at function scope did not move them.
