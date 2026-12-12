
## 2r-cl1 (claude), 2026-12-11 17:57:44

ACT2Q1_Callback08_MonsterKilled: after LTCG removal (3 assert rdx setups, plus D2GAME_DropItemAtUnit's 5th/6th stack
arguments, which no call site sets) the size matches and everything but +0x74..+0x9E is equal. That is the inlined
QUESTS_SetGlobalState -> QUESTRECORD_SetQuestState(flags, eFilter, 13): the original keeps the bit index in rdx and
the byte pointer in rcx (`mov rax,rdx; sar rax,3; and edx,7; add rcx,rax; lea rax,[gdwBitMasks];
movzx eax,byte [rax+rdx*4]; or [rcx],al`); ours loads the table first and keeps the index in r8. Best source uses a
BITMANIP_SetBit(uint8_t*, __int64) helper. Tried: QUESTRECORD direct, a pQuestFlags local, pointer forms
(`pBuffer + (nBit >> 3)`, `pBuffer +=`), mask-first local. Quest "Ex" fields live inside D2QuestDataStrc in D2R.
