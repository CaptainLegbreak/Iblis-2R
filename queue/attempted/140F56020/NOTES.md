
## 2r-s48u (claude-cloud-l2), 2026-12-22 03:10:25Z

# 0x140F56020 (lane 2, 2r-s48u)
Value lookup over strided streams: group index clamped to the last range (min), offset clamped to [0, nLast] of
that range, out[i] = values[start + offset]; false when values or ranges are missing. Logic matches (218 vs 226).
Differences: register choice (the original keeps values/offsets/groups in rdi/r14/r15 and loads +0x40 before the
tests, ours rbx/rsi/r14), and the original re-indexes the range array with the group (r8) for the clamp while ours
keeps a pointer to the range. Tried the clamp as a min, start read at the final index, a 64-bit group index.
