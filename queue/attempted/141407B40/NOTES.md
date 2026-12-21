
## 2r-8hy5 (claude), 2026-12-21 04:01:12Z

# 141407B40 — lite Clear (scalars at 0x38/0x48/0x70/0x80, strings 0x40/0x68/0x78, repeated at 0x50, unknown at 0x08)

Best: candidate.cpp, 180 vs 182. Same instructions in the same order (memset of the 0x70 field gives its own
xor; has-bit tests as `(unsigned char)(bits >> n) & 1`), but registers differ: the original keeps the bits in edx
and the empty-string global in r8, reads the bits before copying this to rbx, and uses rcx for each string; ours
keeps the bits in ecx and uses rdx. Tried a bits local first and reading the global at each use (185).
