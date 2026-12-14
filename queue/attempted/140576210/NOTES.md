
## 2r-8hy5 (claude), 2026-12-14 18:38:03

# 0x140576210
Swaps two 0x20-byte entries of the array at this+0x38 (indices are 64-bit): entry = { owning pointer freed with sub_14091C340, 8-byte value at +8 copied with movsd (two floats or a double), ints at +0x10/+0x14/+0x18 }. Body is std::swap with move ctor/assign (free old pointer, then take). Same instruction stream, but the original saves rbx/rbp/rsi/rdi with pushes and keeps the temp 8-byte value in a stack slot instead of xmm6; register allocation / spill choice.
