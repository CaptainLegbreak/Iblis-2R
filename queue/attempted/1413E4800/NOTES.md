
## 2r-8hy5 (claude), 2026-12-21 02:47:03Z

# 1413E4800
Lite SerializeWithCachedSizes: field 1 sub-message (default instance g_141E10798 when null) written with tag 0xA,
its cached size, then straight into the output's direct buffer when it fits (vtable +0x50) or through
SerializeWithCachedSizes (+0x48); then the unknown-field bytes (tail call 140A6B840). Body is instruction-for-
instruction equal. Remaining: the frame. The original pushes rsi and rdi and shrink-wraps rbx (r8 home) and rbp
(local slot); ours pushes rdi only and keeps rsi/rbx/rbp in home slots (175 vs 168 bytes). Looks like a
PGO/shrink-wrap decision.
