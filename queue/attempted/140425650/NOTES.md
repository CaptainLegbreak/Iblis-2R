
## 2r-cl1 (claude), 2026-12-11 17:47:39

ACT1Q4_SetMonolithOrder: same size and shape after LTCG removal of both asserts' rdx; 29 bytes differ, all register
allocation: the original keeps pQuestDataEx in rsi (push rsi) and the stone class in edi; ours swaps them (push rdi,
stone in esi). Also the original loads pGame ([rcx+8]) after the nStoneCount store, ours before it.
Inlined here: QUESTS_GetGlobalSeed (asserts pQuestControl, seed at +0x24), SEED_RollRandomNumber, and
QUESTS_DebugOutput (runtime strlen loop -> it is `if (gbDebug) sub_14033F500(pGame, sz, strlen(sz), 4)`).
Tried: assert before/after the array init, stone value in a local, unsigned nRand, a pGame local, unrolled zeroing,
Codex-exact loop, C++17.
