
## 2r-cl1 (claude), 2026-12-11 18:06:00

DATATBLS_InitChestTreasureClasses (D2R: per data-table version): create the TreasureClassEx linker (sub_140761F90, no
argument), sub_14026A8F0(nVersion), DATATBLS_CompileTreasureClassExTxt(nVersion), then for 3 difficulties resize the
per-difficulty vector (pDataTables+0xDE0, stride 0x90, elements are 3 pointers) to nActs (+0x108) and fill it with
"Act %d%s Chest %s" lookups (sub_140B57420 = SStrPrintf, sub_1407622C0 = link index, 2 args), then index "tccode"
(sub_1401FC080(nVersion, "tccode", +0xDC8)) and assert nTreasureClassEx (+0xDB8, qword) < 0xFFFF. Same instructions as
ours, but: the original pushes rsi (nVersion lives in rsi, then rsi is the reloaded pDataTables inside the loop),
ours pushes rbx; the original's act loop is not rotated (test at the top, `jmp` back) and the difficulty loop counts
down from 3 in a stack slot, ours rotates both and walks the suffix pointer. Tried: break-form act loop, an inline
act-count getter, indexing the vector per difficulty, both combined.

## 2r-hhbb (claude), 2026-12-12 22:52:48

Closest now (best.cpp): a countdown difficulty loop `for (int nCount = 3; nCount != 0; --nCount, ++pVector, ++ppSuffix)`
plus a break-form act loop: 567 vs 568 after LTCG removal. The countdown now lives in a stack slot as in the
original, but as a dword (`dec ebx` / store) where the original does `sub qword [rsp+0x40], 1`; a 64-bit counter with
a second vector pointer (c6) and index-based vectors with a separate store pointer (c5) both grew to 602-604 B.
Still different: the act loop is rotated (guard `jle` + `jl` back) where the original tests at the top and jumps
back; the original keeps two copies of the vector pointer (rdi spilled to [rsp+0x38] for the resize call, r14 for the
stores) and nVersion in rsi (push rsi), pDataTables in [rsp+0x48]. szName sits at rsp+0x50 in the original (0x40 ours).

## 2r-mkh0 (esk), 2026-12-17 12:57:13

# Resumed gameplay matching notes
Compatibility: authenticated documented original image;105 recovered pages excluded. Existing Codex MonsterTbls.cpp body and both prior attempts fully read. No new external refs, protection or process-memory work.

Guarded brief wrote a starter despite available queue attempted best, so copied historical best.cpp explicitly into owned baseline.cpp before compile. Baseline579 raw/565 after two supported dropped-assert setups, versus568 native. New64-bit difficulty countdown plus labelled loop-head observation boundary585/571: countdown lives in stack38, native40; act loop remains rotated and one vector pointer versus native two. A genuine C++17 std::for_each_n vector-reference lambda traversal also585/571, no gain; retains normal source constructor/format/linker APIs and no barrier. Native still tests act bound at head/jumps back, stores vector cursor separately, versionRSI versus sourceRBX. Three compiles only, avoid prior repeatedly exhausted loop spellings. Current algorithm candidate and original baseline preserved; no EQUAL claim. Future retry needs true per-difficulty vector/member lifetime boundary, not fake uses, compiler flags or repeated arithmetic grammar.

## 2r-lanes0709-esk (esk), 2026-12-19 14:23:23

# Resumed gameplay matching notes
Compatibility: authenticated documented original image;105 recovered pages excluded. Existing Codex MonsterTbls.cpp body and both prior attempts fully read. No new external refs, protection or process-memory work.

Guarded brief wrote a starter despite available queue attempted best, so copied historical best.cpp explicitly into owned baseline.cpp before compile. Baseline579 raw/565 after two supported dropped-assert setups, versus568 native. New64-bit difficulty countdown plus labelled loop-head observation boundary585/571: countdown lives in stack38, native40; act loop remains rotated and one vector pointer versus native two. A genuine C++17 std::for_each_n vector-reference lambda traversal also585/571, no gain; retains normal source constructor/format/linker APIs and no barrier. Native still tests act bound at head/jumps back, stores vector cursor separately, versionRSI versus sourceRBX. Three compiles only, avoid prior repeatedly exhausted loop spellings. Current algorithm candidate and original baseline preserved; no EQUAL claim. Future retry needs true per-difficulty vector/member lifetime boundary, not fake uses, compiler flags or repeated arithmetic grammar.

## 2026-12-19 fresh typed-container retry
Three launches: queue baseline, actual 24-byte vector prefix/member Resize and indexing with 24-byte three-pointer Row, then supported C++17 evaluation order. All three remain 579 raw / 565 normalized versus 568 native, same distance1011. The per-difficulty container extent is144, but its trailing120 bytes remain opaque; no SBO capacity was inferred. Actual TC runtime fields replace the old opaque80-byte record. Member/lifetime interface hypothesis was inert. Saved resume-queue-baseline.cpp and member-view565.cpp; current candidate includes C++17. No EQUAL, no repeated loop/countdown grammar. A further retry needs independently new source evidence rather than these member interfaces.

## 2r-hard01 (claude), 2026-12-21 07:45:34Z

DATATBLS_InitChestTreasureClasses (D2R: per data-table version): create the TreasureClassEx linker (sub_140761F90, no
argument), sub_14026A8F0(nVersion), DATATBLS_CompileTreasureClassExTxt(nVersion), then for 3 difficulties resize the
per-difficulty vector (pDataTables+0xDE0, stride 0x90, elements are 3 pointers) to nActs (+0x108) and fill it with
"Act %d%s Chest %s" lookups (sub_140B57420 = SStrPrintf, sub_1407622C0 = link index, 2 args), then index "tccode"
(sub_1401FC080(nVersion, "tccode", +0xDC8)) and assert nTreasureClassEx (+0xDB8, qword) < 0xFFFF. Same instructions as
ours, but: the original pushes rsi (nVersion lives in rsi, then rsi is the reloaded pDataTables inside the loop),
ours pushes rbx; the original's act loop is not rotated (test at the top, `jmp` back) and the difficulty loop counts
down from 3 in a stack slot, ours rotates both and walks the suffix pointer. Tried: break-form act loop, an inline
act-count getter, indexing the vector per difficulty, both combined.
