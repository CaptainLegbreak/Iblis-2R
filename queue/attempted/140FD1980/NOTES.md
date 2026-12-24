
## 2r-s48u (claude-cloud-l2), 2026-12-22 02:49:49Z

# 0x140FD1980 (lane 2, 2r-s48u)
Sphere shell: for each point in a strided stream, writes (centre - p) * (|d| - r) / |d| in xyz and the signed
distance |d| - r in w; near the centre (|d| < g_141737BD0) xyz is (0, r, 0). Returns true. Written with SSE
intrinsics in the Havok hkVector4 style (dot<3> by three broadcasts, setSelect, setComponent<3> by two shufps).
The loop body matches exactly (223 vs 224 bytes). Remaining: the original saves rbx and keeps pShell in rbx just
to read the radius, then copies the radius xmm1 -> xmm0 -> xmm5; ours reads it straight into xmm5. This looks
like an LTCG-inlined radius getter (a float returned in xmm0) inlined after register allocation; plain inline
helpers fold away. Worth trying with a verified getter under the r8-r11 / late-inline techniques if one exists.
