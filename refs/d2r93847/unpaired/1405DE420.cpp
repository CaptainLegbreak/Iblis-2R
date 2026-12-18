// 0x00000001405DE420  Source/D2Game/Quests/a1q1.cpp
// iblis: std:c++17
// Adapted from Iblis-Codex ACT1Q1_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a1q1.cpp) and D2MOO (MIT):
// Akara's Den of Evil messages: 64 activates her, 76 hands out the reward (a skill point).
struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    void* _unk0x08;
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    void* _unk0x20;
    unsigned short nNPCNo;                           // +0x28
    char _unk0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];
};

struct D2Act1Quest1Strc
{
    char _unk0x00[0x86];
    unsigned char bAkaraActivated;                   // +0x86
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x4];
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0xA7[0x141];
    D2QuestGUIDStrc tQuestPlayerGUIDs;               // +0x1E8
    char _unk0x268[0x8];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
    int nQuestFilter2;                               // +0x2F4
    char _unk0x2F8[0x10];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTRECORD_ClearQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325990
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
void sub_0000000140518D00(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140518D00
void QUESTS_AddPlayerGUID(D2QuestGUIDStrc* pQuestGUID, int nPlayerGUID);   // 0x0000000140518E80

void QUESTRECORD_ResetIntermediateStateFlags(D2BitBufferStrc* hQuestRecord, int nQuest);   // 0x0000000140325930
void sub_00000001402F34F0(D2UnitStrc* pUnit, int nStatId, int nValue, int nLayer);   // 0x00000001402F34F0
int sub_00000001405DE210(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405DE210
int sub_00000001405E2B60(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E2B60

// 0x00000001405DE420
void ACT1Q1_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo != 148)
    {
        return;
    }

    D2UnitStrc* pPlayer = pQuestArg->pPlayer;
    D2GameStrc* pGame = pQuestData->pGame;
    D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
    if (nMessageIndex == 64)
    {
        pQuestData->tQuestDataEx.bAkaraActivated = 1;
        QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a1q1.cpp", 236);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405DE210);
        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
    else if (nMessageIndex == 76)
    {
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) != 1)
        {
            return;
        }

        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 13))
        {
            if (pQuestData->fState != 5)
            {
                QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a1q1.cpp", 247);
                pQuestData->pfSeqFilter(pQuestData);
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_00000001405E2B60, false);
            }

            pQuestData->pfCallback[2] = nullptr;
        }

        QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0);
        QUESTRECORD_ClearQuestState(pQuestFlags, pQuestData->nQuestFilter, 1);
        QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter2, 13);
        QUESTRECORD_SetQuestState(pQuestFlags, pQuestData->nQuestFilter2, 1);
        QUESTRECORD_ResetIntermediateStateFlags(pQuestFlags, pQuestData->nQuestFilter);
        sub_00000001402F34F0(pQuestArg->pPlayer, 5, 1, 0);
        QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a1q1.cpp", 262));
        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
    }
}
