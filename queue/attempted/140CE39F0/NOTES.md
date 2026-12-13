
## 2r-djd1 (claude-cloud-l3), 2026-12-13 09:58:03

# 0x140CE39F0 (lane 3, 2r-djd1)

The 99 bytes in functions.json are only the head: the body jumps to 0x140CE3A53 and 0x140CE3C93, past the listed end,
so the real function is several hundred bytes (frame 0x50, saves rsi/r14/r15/rbx). Head reads: r14 =
sub_140667600(arg2, this->p18); if null return false; rbx = sub_1406C5290(); walk r14->vfunc 0x58 result's +0x10
chain looking for rbx. Needs whole-function work (or a functions.json length fix), not the 99-byte tier.
