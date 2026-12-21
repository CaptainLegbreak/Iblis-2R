
## 2r-cl1 (claude), 2026-12-11 17:57:44

ACT2Q1_Callback08_MonsterKilled: after LTCG removal (3 assert rdx setups, plus D2GAME_DropItemAtUnit's 5th/6th stack
arguments, which no call site sets) the size matches and everything but +0x74..+0x9E is equal. That is the inlined
QUESTS_SetGlobalState -> QUESTRECORD_SetQuestState(flags, eFilter, 13): the original keeps the bit index in rdx and
the byte pointer in rcx (`mov rax,rdx; sar rax,3; and edx,7; add rcx,rax; lea rax,[gdwBitMasks];
movzx eax,byte [rax+rdx*4]; or [rcx],al`); ours loads the table first and keeps the index in r8. Best source uses a
BITMANIP_SetBit(uint8_t*, __int64) helper. Tried: QUESTRECORD direct, a pQuestFlags local, pointer forms
(`pBuffer + (nBit >> 3)`, `pBuffer +=`), mask-first local. Quest "Ex" fields live inside D2QuestDataStrc in D2R.

## 2r-cl07 (claude), 2026-12-12 06:32:09

## 2r-cl07 (claude), 2026-12-12

Still only +0x74..+0x9E. The original loads pBuffer early (`mov rcx,[rcx]`), keeps nBit in rdx, then adds the byte
index to the pointer register (`add rcx,rax`) and only then loads the table address. Two halves reproduce separately
but not together: plain indexing `pBuffer[nBit >> 3] |= gdwBitMasks[nBit & 7]` keeps the early `mov rcx,[rcx]` but
loads the table first; the pointer form `pBuffer += nBit >> 3; *pBuffer |= ...` (or `uint8_t* p = pBuffer + ...`,
or a reference) puts the table lea in the right place but folds the pBuffer load into `add rcx,[rdx]` and keeps nBit
in r8/rax. Tried both with gdwBitMasks extern (marker 0x14165ABB0) and defined; RMW `a = a | m`, `*(p + i)`,
separate byte/idx locals, mask-first local, `/ 8` `% 8` (longer), pBuffer local in SetGlobalState, the
QUESTRECORD_SetQuestState path. Next idea: a /GL build mode.

## 2r-hard01 (claude), 2026-12-21 07:50:21Z

ACT2Q1_Callback08_MonsterKilled: after LTCG removal (3 assert rdx setups, plus D2GAME_DropItemAtUnit's 5th/6th stack
arguments, which no call site sets) the size matches and everything but +0x74..+0x9E is equal. That is the inlined
QUESTS_SetGlobalState -> QUESTRECORD_SetQuestState(flags, eFilter, 13): the original keeps the bit index in rdx and
the byte pointer in rcx (`mov rax,rdx; sar rax,3; and edx,7; add rcx,rax; lea rax,[gdwBitMasks];
movzx eax,byte [rax+rdx*4]; or [rcx],al`); ours loads the table first and keeps the index in r8. Best source uses a
BITMANIP_SetBit(uint8_t*, __int64) helper. Tried: QUESTRECORD direct, a pQuestFlags local, pointer forms
(`pBuffer + (nBit >> 3)`, `pBuffer +=`), mask-first local. Quest "Ex" fields live inside D2QuestDataStrc in D2R.
