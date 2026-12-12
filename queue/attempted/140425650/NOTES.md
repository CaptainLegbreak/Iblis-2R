
## 2r-cl1 (claude), 2026-12-11 17:47:39

ACT1Q4_SetMonolithOrder: same size and shape after LTCG removal of both asserts' rdx; 29 bytes differ, all register
allocation: the original keeps pQuestDataEx in rsi (push rsi) and the stone class in edi; ours swaps them (push rdi,
stone in esi). Also the original loads pGame ([rcx+8]) after the nStoneCount store, ours before it.
Inlined here: QUESTS_GetGlobalSeed (asserts pQuestControl, seed at +0x24), SEED_RollRandomNumber, and
QUESTS_DebugOutput (runtime strlen loop -> it is `if (gbDebug) sub_14033F500(pGame, sz, strlen(sz), 4)`).
Tried: assert before/after the array init, stone value in a local, unsigned nRand, a pGame local, unrolled zeroing,
Codex-exact loop, C++17.

## 2r-cl07 (claude), 2026-12-12 06:29:25

## 2r-cl07 (claude), 2026-12-12

Zeroing nStoneCount before the nStoneOrder loop fixes the store order (the [rcx+8] load now follows the count
store as in the original): 36 bytes differ, all of them the rsi/rdi swap (original: pQuestDataEx in rsi, stone
class in edi; ours the other way). Tried with that order: stone variable at function scope or first declared,
nRand at function scope, short/unsigned stone, szMessage declared first, C++17, unsigned or int modulo,
64-bit counter. None moves the allocation; likely LTCG's own register allocator.
