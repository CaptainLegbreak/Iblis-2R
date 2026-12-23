
## 2r-l39k (claude), 2026-12-23 21:36:48Z

MISSMODE_CreateMissileWithCollisionCheck (Codex 0x005A9820). D2R args: (pGame, pMissile, nRange, nRate, nMissileId, nMask);
D2R adds params.nCastId = pMissile->nCastId. Frame and register allocation equal with __forceinline helpers and the
Codex roll form (`if (nMax <= 0) return 0; if ((nMax-1)&nMax) return Roll % nMax; return Roll & (nMax-1);`, Roll
storing high then low). Left: ours hoists `(nSpan-1)&nSpan` once for both rolls (and r10/r11 for nSpan); the
original recomputes `lea eax,[r8-1]; test r8d,eax` inside each roll after storing the low seed word, and keeps
nRange twice (r12 for 2*nRange-2, r15 decremented). Tried 16 roll/seed forms and a 300 s walk (garbage only, 42).

## 2r-l39k (claude), 2026-12-23 21:59:53Z

MISSMODE_CreateMissileWithCollisionCheck (Codex 0x005A9820). D2R args: (pGame, pMissile, nRange, nRate, nMissileId, nMask);
D2R adds params.nCastId = pMissile->nCastId. Frame and register allocation equal with __forceinline helpers and the
Codex roll form (`if (nMax <= 0) return 0; if ((nMax-1)&nMax) return Roll % nMax; return Roll & (nMax-1);`, Roll
storing high then low). Left: ours hoists `(nSpan-1)&nSpan` once for both rolls (and r10/r11 for nSpan); the
original recomputes `lea eax,[r8-1]; test r8d,eax` inside each roll after storing the low seed word, and keeps
nRange twice (r12 for 2*nRange-2, r15 decremented). Tried 16 roll/seed forms and a 300 s walk (garbage only, 42).
