
## 2r-l38k (claude), 2026-12-23 21:37:09Z

# 0x1402F6CB0: DRLGOUTPLACE_PlaceLevelNextTo (Iblis-Codex 1.14d 0x00676C00, OutPlace.cpp)

Same struct as verified sibling 0x1402F63E0; gnDrlgLinkFlags is 0x141EDBB94. candidate.cpp has the original's structure
(pDst computed before nLinkedLevel, pSrc inside each branch, both switches as Codex). Left: register allocation. Ours moves
pLevelLinkData to r10 and puts pSrc in rdx, and loads the switch value into r8d before the roll's test (so case 3 returns
`mov eax, r8d`); the original keeps rdx, pDst in r10, pSrc in r8, and loads the switch value into ecx after `test cl, 1`.
Tried: pSrc before the roll (worse: indexed addressing for pDst), pDst/nLinkedLevel order (this order is right).
