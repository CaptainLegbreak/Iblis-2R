
## 2r-iale (claude), 2026-12-21 11:57:43Z

# 0x140B86670

Converts 504-byte records to named entries and appends them via the 600-byte vector.

707 vs 708 bytes (-1). At +0x03, 55 vs 41, MSVC pushes RBP instead of R14. Stack frame 0x360 vs 0x370.

Tried inlining the category mapping, changing optional ID copy and move order, caching the source range, explicit capacity flags and C++17. The original list starts at RSP+0x50. Check its stack allocation and loop induction register.
