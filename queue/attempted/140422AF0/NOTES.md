
## 2r-cl1 (claude), 2026-12-11 17:37:55

ACT1Q3_SetRewardGranted: with build/ltcg_dropped_args.json both asserts' rdx setups are removed and every byte
matches except one scheduling difference: the original emits `mov byte [rax+12h],0` (pQuestData->bActive = 0) AFTER
`cmp dword [g_141D70684],0`, ours before it. Tried: inline QUESTS_DebugOutput wrapper, reading the flag into a local
first (adds a byte), bool field, volatile store, unsigned/struct global, C++17, `!= 0`. Likely LTCG's own scheduler
(the code was generated at link time). Note: the QUESTRECORD set/clear only gives `or/and byte [rax+6]` with a
mask-table form; shift forms give bts/btr. QUESTS_GetQuestData is inlined (walk pQuestControl->pFirst via +0x310).
