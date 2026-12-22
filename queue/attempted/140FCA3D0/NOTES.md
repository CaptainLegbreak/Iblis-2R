
## 2r-l4k9 (claude-cloud-l4), 2026-12-22 00:17:22Z

# 0x140FCA3D0 (lane 4, 2r-l4k9)

Tried lane 1's technique with the verified 0x140805540 (fill helper) in the unit, anonymous namespace, noinline.
No change to the register choice: ours keeps pTarget in r10 and switches on r9d (81 B); the original keeps pTarget in
r9 and switches on edx (78 B). Tried an if-chain on a local format (71 B, no switch), inverted checks, re-reading
pUploader->pTarget, and a switch with break/default. Probably plain allocator choice rather than callee knowledge.
