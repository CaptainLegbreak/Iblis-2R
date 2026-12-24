
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:48:26Z

# 0x140EABB10 (lane 2, 2r-s48u)
Writes four corner UVs (globals 0x141C37918, B20, B30, B28, loaded into locals first) into each quad of a
strided vertex stream {pData, nCount +8, nStride +0xC; size = nStride ? nStride*nCount : 8}.
Logic and loop shape match; 240 vs 224 bytes. Differences: the original keeps the stride in ecx (ours r10d),
saves xmm6/xmm7 in the prologue (ours inside the non-empty path) and has no padding before the loop.
Tried float locals, Vec2 locals (trivial copy spills to the stack; the original's loop colouring appears only
then), a memberwise-copy Vec2, a GetSize() helper, and direct float stores.
