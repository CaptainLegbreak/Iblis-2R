
## 2r-iale (claude), 2026-12-21 11:57:43Z

# 0x14058C3E0

Reserves and appends a 232-byte record with a shared owner and value blocks.

410 vs 327 bytes (+83). At +0x00, 48 vs 40, MSVC saves RBX in its home slot instead of pushing it. The surveyed range ends at a branch to 0x14058C56F, before the reference release and return.

Tried C++17, pointer and scalar arguments, and a shared reference copy with interlocked acquisition. Check the unwind boundary at 0x14058C527 before retrying.
