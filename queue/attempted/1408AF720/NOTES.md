
## 2r-m19c (claude), 2026-12-22 13:00:25Z

# 0x1408AF720: one loop-head padding away

`Reserve(0x100)` of a pool's component vector (component 0x290 bytes). What was missing in the earlier source: the copy helper 0x1408C55B0 is
`allocator_traits::construct(allocator, where, value)`, its first argument dropped by the link (already in the table), and the helper that copies the
range ends with the backout's empty destroy `0x1405B70D0(pDst, pDst)`.
Left: with the allocator argument in the call our loop is 2 bytes longer and the compiler pads its head to 16 (11 bytes of nop); the original has no
padding, and `ltcg.strip` keeps the padding when it removes the `xor ecx, ecx`. Other values for the argument and five loop forms give the same nop.
Needs either a loop form that is not padded or strip() to drop a padding run that the image does not have.
