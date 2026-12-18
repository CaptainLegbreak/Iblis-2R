// 0x00000001405F06F0  Source/D2Game/Quests/a3q5.cpp
// Adapted from Iblis-Codex ACT3Q5_Callback08_MonsterKilled (1.14d, Source/D2Game/Quests/a3q5.cpp) and D2MOO (MIT):
// a council member died: the last ones drop Khalim's Flail or a Horadric Cube for those who miss them, and when
// the counted monsters are all dead the quest moves on.
struct D2UnitStrc;
struct D2ItemDropStrc;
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

struct D2Act3Quest5Strc
{
    int nLastKilledMonsterGUID;                      // +0x00
    unsigned char bOrmusActivated;                   // +0x04
    unsigned char bMonstersSpawned;                  // +0x05
    char _unk0x06[0x6];
    unsigned char bOrbSmashed;                       // +0x0C
    unsigned char bFlailDropped;                     // +0x0D
    unsigned char bCubeDropped;                      // +0x0E
    char _unk0x0F[0x1];
    int nMonsterGUIDs[8];                            // +0x10
    int nSpawnCount;                                 // +0x30
    int nMonstersLeftToKill;                         // +0x34
    char _unk0x38[0x4];
    int nFlailsMissing;                              // +0x3C
    int nHoradricCubesMissing;                       // +0x40
};

struct D2Act3Quest2Strc
{
    char _unk0x00[0x1C];
    int nFlailsDropped;                              // +0x1C
    char _unk0x20[0x7];
    unsigned char bFlailDropped;                     // +0x27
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
        D2Act3Quest5Strc tQuestDataEx;               // +0x20
        D2Act3Quest2Strc tAct3Quest2;                // +0x20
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

void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
void QUESTS_DebugOutput(struct D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
void sub_000000014034F010(D2UnitStrc* pUnit, int nValue);   // 0x000000014034F010
void UNITS_SetDropItemCode(D2UnitStrc* pUnit, unsigned int dwCode);   // 0x000000014034F390
D2UnitStrc* D2GAME_DropItemAtUnit(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nArg6, int nArg7);   // 0x000000014043FBF0
int sub_00000001405F0460(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F0460
int ACT3Q5_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F20A0
int ACT3Q5_UnitIterate_UpdateQuestStateAfterMonsterKill(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F0B30
int sub_00000001405F0D20(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F0D20
int sub_00000001405F0CA0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F0CA0
int sub_00000001405F0D90(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405F0D90

// 0x00000001405F06F0
void ACT3Q5_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    QUESTS_DebugOutput(pQuestData->pGame, "killed boss for quest", "D2Game\\src\\Quests\\a3q5.cpp", 841);
    D2Act3Quest5Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    int i;
    if (UNITS_GetUnitClassId(pQuestArg->pTarget, "D2Game\\src\\Quests\\a3q5.cpp", 844) == 366)
    {
        sub_000000014034F010(pQuestArg->pTarget, 1);
        return;
    }

    if (!pQuestDataEx->bFlailDropped || !pQuestDataEx->bCubeDropped)
    {
        pQuestDataEx->nFlailsMissing = 0;
        pQuestDataEx->nHoradricCubesMissing = 0;
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405F0460);
    }

    if (!pQuestDataEx->bFlailDropped)
    {
        UNITS_SetDropItemCode(pQuestArg->pTarget, ' 1fq');
        int nFlailsDropped = 0;
        for (i = 0; i < pQuestDataEx->nFlailsMissing; ++i)
        {
            int nItemLevel;
            if (D2GAME_DropItemAtUnit(pQuestData->pGame, pQuestArg->pTarget, 7, &nItemLevel, nullptr, -1, 0))
            {
                ++nFlailsDropped;
            }
        }

        if (nFlailsDropped)
        {
            pQuestDataEx->bFlailDropped = 1;
            D2QuestDataStrc* pQuestData16 = QUESTS_GetQuestData(pQuestData->pGame, 16);
            if (pQuestData16)
            {
                D2Act3Quest2Strc* pQuestDataEx16 = &pQuestData16->tAct3Quest2;
                pQuestDataEx16->nFlailsDropped += nFlailsDropped;
                pQuestDataEx16->bFlailDropped = 1;
            }
        }
    }
    else if (!pQuestDataEx->bCubeDropped)
    {
        pQuestDataEx->bCubeDropped = 1;
        UNITS_SetDropItemCode(pQuestArg->pTarget, ' xob');
        for (i = 0; i < pQuestDataEx->nHoradricCubesMissing; ++i)
        {
            int nItemLevel;
            D2GAME_DropItemAtUnit(pQuestData->pGame, pQuestArg->pTarget, 2, &nItemLevel, nullptr, -1, 0);
        }
    }

    if (!pQuestData->bNotIntro || pQuestDataEx->nMonstersLeftToKill <= 0)
    {
        return;
    }

    --pQuestDataEx->nMonstersLeftToKill;
    if (pQuestDataEx->nMonstersLeftToKill)
    {
        return;
    }

    pQuestDataEx->nLastKilledMonsterGUID = UNITS_GetUnitId(pQuestArg->pTarget, "D2Game\\src\\Quests\\a3q5.cpp", 896);
    pQuestData->nStatusFlags = 0;
    if (pQuestDataEx->bOrbSmashed)
    {
        QUESTS_StateDebug(pQuestData, 7, "D2Game\\src\\Quests\\a3q5.cpp", 900);
        QUESTS_UnitIterate(pQuestData, 13, nullptr, ACT3Q5_UnitIterate_StatusCyclerEx, true);
    }
    else
    {
        QUESTS_StateDebug(pQuestData, 6, "D2Game\\src\\Quests\\a3q5.cpp", 905);
        QUESTS_UnitIterate(pQuestData, 4, nullptr, ACT3Q5_UnitIterate_StatusCyclerEx, true);
    }

    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT3Q5_UnitIterate_UpdateQuestStateAfterMonsterKill);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405F0D20);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405F0CA0);
    SUNIT_IterateUnitsOfType(pQuestArg->pGame, 0, pQuestArg->pTarget, sub_00000001405F0D90);
    QUESTS_SetGlobalState(pQuestData->pGame, 21, 13);
}
