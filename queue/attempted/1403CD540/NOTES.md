
## 2r-cl1 (claude), 2026-12-11 17:47:39

ACT1Q4_SetMonolithOrder: same size and shape after LTCG removal of both asserts' rdx; 29 bytes differ, all register
allocation: the original keeps pQuestDataEx in rsi (push rsi) and the stone class in edi; ours swaps them (push rdi,
stone in esi). Also the original loads pGame ([rcx+8]) after the nStoneCount store, ours before it.
Inlined here: QUESTS_GetGlobalSeed (asserts pQuestControl, seed at +0x24), SEED_RollRandomNumber, and
QUESTS_DebugOutput (runtime strlen loop -> it is `if (gbDebug) sub_14031BB80(pGame, sz, strlen(sz), 4)`).
Tried: assert before/after the array init, stone value in a local, unsigned nRand, a pGame local, unrolled zeroing,
Codex-exact loop, C++17.

## 2r-cl07 (claude), 2026-12-12 06:29:25

## 2r-cl07 (claude), 2026-12-12

Zeroing nStoneCount before the nStoneOrder loop fixes the store order (the [rcx+8] load now follows the count
store as in the original): 36 bytes differ, all of them the rsi/rdi swap (original: pQuestDataEx in rsi, stone
class in edi; ours the other way). Tried with that order: stone variable at function scope or first declared,
nRand at function scope, short/unsigned stone, szMessage declared first, C++17, unsigned or int modulo,
64-bit counter. None moves the allocation; likely LTCG's own register allocator.

## 2r-root-esk (esk), 2026-12-16 17:32:56

Root retry (2026-12-16): began from actual queue best, explicitly cached QUESTS_GetGlobalSeed before loop (the saved best lacked cache despite old notes). Reproduced normalized 407B/36diff baseline. Additional grounded tests: memset zeroing worsens to72diff; uint64 stone with32bit print cast unchanged36diff; union int/short stone representation moves quest pointer into correct RSI but swaps stone/counter into RBX/RDI and changes save/assert block ordering (55diff;50diff with count zero after order). Signed64 counter and unsigned-short union member do not help. Best remains preexisting36diff baseline. No EQUAL. A union field makes register allocator choose RSI, so the remaining choice is sensitive to representation, not fixed by ABI.
Compatibility source uses authenticated documented original image; recovered code ranges are excluded, target resident and available. Full Codex reference checkout restored; codex_convert attempted but produces undeclared gbQuestDebug error; body already based on credited Codex source.

## 2r-hard01 (claude), 2026-12-21 07:49:59Z

ACT1Q4_SetMonolithOrder: same size and shape after LTCG removal of both asserts' rdx; 29 bytes differ, all register
allocation: the original keeps pQuestDataEx in rsi (push rsi) and the stone class in edi; ours swaps them (push rdi,
stone in esi). Also the original loads pGame ([rcx+8]) after the nStoneCount store, ours before it.
Inlined here: QUESTS_GetGlobalSeed (asserts pQuestControl, seed at +0x24), SEED_RollRandomNumber, and
QUESTS_DebugOutput (runtime strlen loop -> it is `if (gbDebug) sub_14031BB80(pGame, sz, strlen(sz), 4)`).
Tried: assert before/after the array init, stone value in a local, unsigned nRand, a pGame local, unrolled zeroing,
Codex-exact loop, C++17.

## 2r-cm02 (claude), 2026-12-21 13:08:51Z

## 2r-cm02 (claude), 2026-12-21

Close-miss sweep (see work/scan/close_miss_forms.md). Started from variant C (pSeed cached, count zero before order loop) which gives 421 raw / 36 differing after LTCG dropped-arg removal. Tried 12 new forms (no nMax, for counter, order pointer, pGame local, unsigned short/uint stone, nRand hoisted, pSeed declared first, do-while, != counter, unrolled zeroing, unsigned counter). Best stays 36-byte rsi/rdi register swap at prologue.
