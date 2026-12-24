
## 2r-cl1 (claude), 2026-12-11 18:45:25

1528 B quest callback: two PLAYER_GetQuestFlags (sub_1402C4E80) passes, three QUESTS_StateDebug states, the 'deciphered scroll' QUESTS_DebugOutput, sub_14031BC90/sub_14031E2A0 updates, a vcall at [unit+0x308] and [vtbl+0x70], an allocator-backed buffer and a tail call to sub_140320230. Codex body exists; expect several cross-file inlines.

## 2r-8hy5 (claude), 2026-12-14 16:31:01

Not worked in depth: large quest callback (1528 B) with cross-file inlining; not worked in depth this pass. Only the brief starter was compiled.

## 2r-big1 (claude), 2026-12-21 10:05:06Z

codex_convert draft (ACT1Q4_Callback11_ScrollMessage) fails compile at dwUnitGUID unknown override; 1528-B x64 quest callback with many asserts; no source written yet. Working from codex alone does not close the gap because the D2R build rewrote/refactored the body; needs full disassembly rebuild. Codex draft is in codex_draft.cpp.
