
## 2r-s48u (claude-cloud-l2), 2026-12-22 01:47:48Z

# 0x140921280: condition: the unit's (context->pUnit) holder (vcall slot 0x50) has an active player (+0x1B08), the
# unit's state +0x58 <= 2, mode +0x5C not 6/7, stage +0x64 <= 1, and this->nWanted (+8) equals the level from the
# player's flags (+0x1AF0 bits 5/6: base +0x104 of the range at this+0x10 for both, +1 for bit 5, +2 for bit 6,
# clamped to [+0x108, +0x10C]; 0 with neither, unclamped)

candidate.cpp: 201 vs 223 bytes. Right: the clamp is shared after the three branches; the no-flag case returns 0
before it (the original then tests nWanted == 0); unsigned bitfields give the `and eax,0x60; cmp al,0x60`.
Left: (1) the original reads the single bits as `mov eax,edx; shr eax,5; test al,1` and `shr edx,6; test dl,1`,
ours `test al,0x20`/`test al,0x40` (tried `== 1`, bool bitfields (worse), plain shifts); (2) the original loads
nWanted into r8d right after the range pointer, before the branches; (3) bActive is read with movzx + test.

## 2r-s48u (claude-cloud-l2), 2026-12-22 02:39:11Z

# 0x140921280: condition: the unit's (context->pUnit) holder (vcall slot 0x50) has an active player (+0x1B08), the
# unit's state +0x58 <= 2, mode +0x5C not 6/7, stage +0x64 <= 1, and this->nWanted (+8) equals the level from the
# player's flags (+0x1AF0 bits 5/6: base +0x104 of the range at this+0x10 for both, +1 for bit 5, +2 for bit 6,
# clamped to [+0x108, +0x10C]; 0 with neither, unclamped)

candidate.cpp: 201 vs 223 bytes. Right: the clamp is shared after the three branches; the no-flag case returns 0
before it (the original then tests nWanted == 0); unsigned bitfields give the `and eax,0x60; cmp al,0x60`.
Left: (1) the original reads the single bits as `mov eax,edx; shr eax,5; test al,1` and `shr edx,6; test dl,1`,
ours `test al,0x20`/`test al,0x40` (tried `== 1`, bool bitfields (worse), plain shifts); (2) the original loads
nWanted into r8d right after the range pointer, before the branches; (3) bActive is read with movzx + test.

## 2r-s48u retry, 2026-12-22
A bool helper on the player, `bool HasFlag(int nBit) const { return (nFlags >> nBit) & 1; }`, gives the original's
`shr; test al,1` bit tests (213 vs 223 bytes now). Still left: nWanted loaded into r8d before the branches, and
bActive read with movzx + test (a bool local and `GetLevel(...) == nWanted` don't change it; the latter is worse).
