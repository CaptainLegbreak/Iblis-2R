
## 2r-s48u (claude-cloud-l2), 2026-12-22 06:40:44Z

# 0x141061ED0 (lane 2, chat 2r-s48u)
Member returning a 16-byte view {ptr, count, stride} by hidden pointer. Checks flag bit 2 at +0x3C and global 0x141D38140,
then the first descriptor (inline or heap small-buffer at +8; kind 2 bits ==2, format 3 bits ==7), calls 0x1410CC2F0 for
{offset, stride} and returns {(base & ~0xF) + offset, count, stride}.
candidate.cpp (vD) has all logic and order right. Left: the image zeroes r8 once, uses it for the `nSize >= 0` compare and
stores it for the failure result (and a dead `mov esi, r8d`); our compile uses immediates / xor eax at each store.
Tried: shared-tail locals, n = 0 on failure, direct stride store, goto tail, constructor-based returns. Released.
