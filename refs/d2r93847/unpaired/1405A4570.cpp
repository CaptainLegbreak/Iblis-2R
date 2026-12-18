// 0x00000001405A4570  Source/D2Game/Quests/a2q3.cpp
// Adapted from Iblis-Codex ACT2Q3_Callback11_ScrollMessage (1.14d, Source/D2Game/Quests/a2q3.cpp) and D2MOO (MIT):
// Tainted Sun messages: 348 (Drognan) starts the quest, 362-372 are the scroll read in town.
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

struct D2Act2Quest1Strc
{
    char _unk0x00[0x10];
    unsigned char bAtmaActivated;                    // +0x10
    char _unk0x11[0x7];
    unsigned char bRewardPending;                    // +0x18
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);
typedef void(*QUESTCALLBACK)(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    int _unk0x04;
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    unsigned char bActive;                           // +0x12
    unsigned char fLastState;                        // +0x13
    unsigned char fState;                            // +0x14
    char _unk0x15[0x3];
    int nSeqId;                                      // +0x18
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act2Quest1Strc tQuestDataEx;                   // +0x20
    char _unk0x39[0x1AF];
    D2QuestGUIDStrc tQuestPlayerGUIDs;               // +0x1E8
    char _unk0x268[0x8];
    QUESTCALLBACK pfCallback[15];                    // +0x270
    char _unk0x2E8[0x8];
    int nQuestFilter;                                // +0x2F0
    char _unk0x2F4[0x14];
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

void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
int sub_00000001405A41D0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A41D0
int sub_00000001405A70F0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A70F0

// 0x00000001405A4570
void ACT2Q3_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    int bScrollRead = 0;
    switch (pQuestArg->nMessageIndex)
    {
    case 348:
        if (pQuestData->bNotIntro && pQuestArg->nNPCNo == 177)
        {
            if (pQuestData->fLastState == 1)
            {
                pQuestData->nStatusFlags = 0;
                QUESTS_UnitIterate(pQuestData, 2, nullptr, sub_00000001405A70F0, false);
            }

            if (pQuestData->fState == 1)
            {
                QUESTS_StateDebug(pQuestData, 2, "D2Game\\src\\Quests\\a2q3.cpp", 191);
                SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405A41D0);
            }
        }
        break;
    case 362:
    case 363:
    case 364:
    case 365:
    case 366:
    case 367:
    case 368:
    case 369:
    case 370:
    case 371:
    case 372:
        bScrollRead = 1;
        break;
    }

    if (bScrollRead)
    {
        D2GameStrc* pGame = pQuestArg->pGame;
        D2BitBufferStrc* pQuestFlags = UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty];
        if (pQuestData->fState != 5 && pQuestData->bNotIntro == 1 && QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 13))
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 13, nullptr, sub_00000001405A70F0, false);
            QUESTS_StateDebug(pQuestData, 5, "D2Game\\src\\Quests\\a2q3.cpp", 206);
            pQuestData->pfSeqFilter(pQuestData);
        }

        sub_0000000140518D00(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1))
        {
            QUESTRECORD_SetQuestState(pQuestFlags, 11, 0);
            QUESTRECORD_ClearQuestState(pQuestFlags, 11, 1);
            QUESTS_AddPlayerGUID(&pQuestData->tQuestPlayerGUIDs, UNITS_GetUnitId(pQuestArg->pPlayer, "D2Game\\src\\Quests\\a2q3.cpp", 215));
            if (!pQuestData->bNotIntro)
            {
                QUESTS_SetGlobalState(pQuestData->pGame, 11, 13);
            }
        }
    }
}
