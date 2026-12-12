
## 2r-cl1 (claude), 2026-12-11 18:06:00

DATATBLS_InitChestTreasureClasses (D2R: per data-table version): create the TreasureClassEx linker (sub_1407D2ED0, no
argument), sub_1402B2670(nVersion), DATATBLS_CompileTreasureClassExTxt(nVersion), then for 3 difficulties resize the
per-difficulty vector (pDataTables+0xDE0, stride 0x90, elements are 3 pointers) to nActs (+0x108) and fill it with
"Act %d%s Chest %s" lookups (sub_140BD20D0 = SStrPrintf, sub_1407D3200 = link index, 2 args), then index "tccode"
(sub_1402413D0(nVersion, "tccode", +0xDC8)) and assert nTreasureClassEx (+0xDB8, qword) < 0xFFFF. Same instructions as
ours, but: the original pushes rsi (nVersion lives in rsi, then rsi is the reloaded pDataTables inside the loop),
ours pushes rbx; the original's act loop is not rotated (test at the top, `jmp` back) and the difficulty loop counts
down from 3 in a stack slot, ours rotates both and walks the suffix pointer. Tried: break-form act loop, an inline
act-count getter, indexing the vector per difficulty, both combined.
