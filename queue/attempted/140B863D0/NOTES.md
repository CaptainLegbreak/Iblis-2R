
## 2r-iale (claude), 2026-12-21 11:57:43Z

# 0x140B863D0

Converts 552-byte records to named entries and appends them via the 600-byte vector.

661 vs 663 bytes (-2). At +0x04, 57 vs 56, MSVC pushes R15 instead of R14. Stack frame 0x300 vs 0x310.

Tried inlining the category mapping, changing optional ID copy and move order, caching the source range, explicit capacity flags and C++17. The original list starts at RSP+0x50. Check its stack allocation and loop induction register.
