// 0x00000001405F1440  Source/D2Game/Quests/a3q6.cpp
// Adapted from Iblis-Codex ACT3Q6_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a3q6.cpp) and D2MOO (MIT):
// Mephisto died: the killer's quest states are set, the party is told, the Hell gate opens and the soulstones
// still owed are dropped.
struct D2UnitStrc;
struct D2ItemDropStrc;
struct D2BitBufferStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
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

struct D2Act3Quest6Strc
{
    unsigned char bTimerStarted;                     // +0x00
    unsigned char bHellGatePortalInitialized;        // +0x01
    char _unk0x02[0x1];
    unsigned char bOrmusActivated;                   // +0x03
    int nHellGatePortalGUID;                         // +0x04
    char _unk0x08[0x4];
    int nHellGatePortalObjectMode;                   // +0x0C
    char _unk0x10[0x4];
    int nSoulStonesDropped;                          // +0x14
    unsigned char bSoulStoneDropped;                 // +0x18
    char _unk0x19[0x3];
    int nSoulstonesToDrop;                           // +0x1C
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    unsigned int dwFrameCnt[8];                      // +0x98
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
    union
    {
        D2Act3Quest6Strc tQuestDataEx;               // +0x20
        char _unk0x20[0x1C8];
    };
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

typedef int (*QUESTTIMER)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);

void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
void QUESTS_DebugOutput(struct D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void sub_0000000140078D20_DeleteLock(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg, int nUnused);   // 0x0000000140078D20
// iblis: differs 0x140078D20 is one folded empty body; here it stands for 1.14d's D2Game_10034_Return(quest, arg, 62)
void sub_0000000140078D20_DeleteLock(D2GameStrc* pGame, int nSoulStonesDropped);   // 0x0000000140078D20
// iblis: differs the same folded empty body, here 1.14d's ACT4Q3_OnSoulstonesDropped(game, count)
void sub_00000001405EC980(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2BitBufferStrc* pQuestFlags);   // 0x00000001405EC980
void QUESTS_CreateTimer(D2QuestDataStrc* pQuestData, QUESTTIMER pfTimer, int nTicks);   // 0x0000000140518680
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nArg6, int nArg7);   // 0x000000014043FBF0
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
void sub_00000001405A2B10(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);   // 0x00000001405A2B10
int sub_00000001405F19B0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F19B0
int sub_00000001405F1AE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F1AE0
int sub_00000001405F1A60(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F1A60
int sub_00000001405F1B50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F1B50
int sub_00000001405ECA00(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x00000001405ECA00

static __forceinline D2BitBufferStrc* QUESTS_GetPlayerQuestRecord(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x00000001405F1440
void ACT3Q6_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    int nItemLevel;
    QUESTS_DebugOutput(pQuestData->pGame, "killed boss for quest", "D2Game\\src\\Quests\\a3q6.cpp", 563);
    QUESTS_StateDebug(pQuestData, 6, "D2Game\\src\\Quests\\a3q6.cpp", 564);
    pQuestData->pfCallback[10] = sub_00000001405A2B10;
    D2Act3Quest6Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    if (pQuestData->bNotIntro)
    {
        if (pQuestArg->pPlayer && !QUESTRECORD_GetQuestState(QUESTS_GetPlayerQuestRecord(pQuestData->pGame, pQuestArg->pPlayer), 22, 0))
        {
            sub_0000000140078D20_DeleteLock(pQuestData, pQuestArg, 62);
            if (!QUESTRECORD_GetQuestState(QUESTS_GetPlayerQuestRecord(pQuestData->pGame, pQuestArg->pPlayer), 22, 11))
            {
                ++pQuestData->tQuestDataEx.nSoulstonesToDrop;
            }

            D2GameStrc* pGame = pQuestData->pGame;
            sub_00000001405EC980(pQuestArg->pGame, pQuestArg->pPlayer, UNITS_GetPlayerData(pQuestArg->pPlayer)->pQuestData[pGame->nDifficulty]);
        }

        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405F19B0);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405F1AE0);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405F1A60);
        SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405F1B50);
        if (!pQuestDataEx->bTimerStarted)
        {
            QUESTS_CreateTimer(pQuestData, sub_00000001405ECA00, 12);
            pQuestDataEx->bTimerStarted = 1;
        }
    }

    QUESTS_SetGlobalState(pQuestArg->pGame, 22, 13);
    if (pQuestDataEx->bHellGatePortalInitialized)
    {
        D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nHellGatePortalGUID);
        if (pObject)
        {
            UNITS_ChangeAnimMode(pObject, 1);
            const int nClassId = UNITS_GetUnitClassId(pObject, "D2Game\\src\\Quests\\a3q6.cpp", 602);
            const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(pQuestData->pGame->nDataSet, nClassId);
            EVENT_SetEvent(pQuestData->pGame, pObject, 1, pQuestData->pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt[1] >> 8), 0, 0, 0);
        }
    }

    pQuestDataEx->nHellGatePortalObjectMode = 2;
    UNITS_SetDropItemCode(pQuestArg->pTarget, ' ssm');
    for (int i = 0; i < pQuestDataEx->nSoulstonesToDrop; ++i)
    {
        if (D2GAME_DropItemAtUnit(pQuestArg->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, -1, 0))
        {
            ++pQuestDataEx->nSoulStonesDropped;
            pQuestDataEx->bSoulStoneDropped = 1;
        }
    }

    sub_0000000140078D20_DeleteLock(pQuestData->pGame, pQuestDataEx->nSoulStonesDropped);
    QUESTS_TriggerFX(pQuestData->pGame, 11);
}
