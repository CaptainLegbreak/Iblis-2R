
## 2r-l38k (claude), 2026-12-23 21:31:46Z

# 0x1402FE450: DRLGTILESUB_ReplaceSubPreset (D2R form)

It is Iblis-Codex's DRLGTILESUB_ReplaceSubPreset (1.14d 0x0066F520, TileSub.cpp): arguments (nVersion, nX, nY, pCallbacks,
pSubstGroup box, pLvlSubTxt record, nOffset); the record's wall grid is at +0x200, floor grid at +0x2A0, layer flags via +0x158.
Its sibling 0x1402FF2F0 (DRLGTILESUB_TestSubstGroupTiles) matched with the same structs.

best.cpp is equal except register allocation at the top: ours homes nY ([rsp+0x18] at entry) and reloads it, the original keeps
nY in r9d through both idivs; that moves the floor flags to r8 (original rcx) and j to r9d (original r8d). The
nX -= nX % size / nY -= ... form is right (the results go to the homes of nX and nY in both).
Tried: Codex's order (pLevel and nBase read first), ternary vs helper accessors (helpers are worse), if-statements, moving
nSubX/nSubY. equiv.py refuses (the extra home store/reload).
