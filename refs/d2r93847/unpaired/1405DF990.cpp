// 0x00000001405DF990  Source/D2Game/Quests/a1q4.cpp
// Adapted from Iblis-Codex ACT1Q4_Callback03_ChangedLevel (1.14d, Source/D2Game/Quests/a1q4.cpp) and D2MOO (MIT):
// entering Tristram opens the Cain rescue, leaving town drops the player from the quest's list, entering town spawns
// Cain there when it is pending, and reaching the Dark Wood starts the quest. D2R keeps the quest's extra data inside
// the quest object at +0x20.
struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
};

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;
struct D2QuestGUIDStrc;
struct D2DynamicPathStrc;

struct D2StaticPathStrc
{
    unsigned char pad0000[0x10];
    int nX;                                          // +0x10
    int nY;                                          // +0x14
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                         // +0x00
    unsigned char pad0004[0x34];
    union
    {
        D2DynamicPathStrc* pDynamicPath;             // +0x38
        D2StaticPathStrc* pStaticPath;               // +0x38
    };
};

struct D2Act1Quest4Strc
{
    char _unk0x00[0x50];
    unsigned char bCompleted;                        // +0x50
    unsigned char bCainInTownSpawned;                // +0x51
    unsigned char bCainInTownSpawnPending;           // +0x52
    char _unk0x53[0x5];
    int nInifussTreeObjectMode;                      // +0x58
    char _unk0x5C[0x14];
    int nCainObjectGUID;                             // +0x70
    unsigned char bCainObjectInitialized;            // +0x74
    char _unk0x75[0x4B];
    char pQuestGUID[0x84];                           // +0xC0
};

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    char _unk0x10[0x4];
    unsigned char fState;                            // +0x14
    char _unk0x15[0x7];
    unsigned char nStatusFlags;                      // +0x1C
    char _unk0x1D[0x3];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0x164[0x18C];
    int nQuestFilter;                                // +0x2F0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char _unk0x08[0x10];
    D2UnitStrc* pPlayer;                             // +0x18
    char _unk0x20[0x8];
    int nOldLevel;                                   // +0x28
    char _unk0x2C[0x4];
    int nNewLevel;                                   // +0x30
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void QUESTS_DebugOutput(D2GameStrc* pGame, const char* szMessage, const char* szFile, int nLine);   // 0x00000001405182B0
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState, const char* szFile, int nLine);   // 0x0000000140517AB0
void QUESTS_UnitIterate(D2QuestDataStrc* pQuest, int nIterateState, D2UnitStrc* pUnit, QUESTUNITITERATE pfIterate, bool bIterate);   // 0x0000000140517B40
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140490DE0
int ACT1Q4_UnitIterate_StatusCyclerEx(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E2D40
int ACT1Q4_UnitIterate_UpdateQuestStateFlags(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405E0580
int ACT1Q4_UnitIterate_AddPlayerGUIDs(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArg);   // 0x00000001405E0780
void QUESTS_QuickRemovePlayerGUID(D2QuestDataStrc* pQuest, D2QuestArgStrc* pQuestArg);   // 0x0000000140518420
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
int QUESTS_FastRemovePlayerGUID(D2QuestGUIDStrc* pGUIDs, int nUnitGUID); // 0x0000000140517F30
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014048FE80
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void ACT1Q4_SpawnCainInTown(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x00000001405DCAA0
void ACT1Q4_UpdateObjects(D2QuestDataStrc* pQuestData, bool bUseRemovalTimer, bool bMoveCainToTown);   // 0x00000001405E3280
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0
int PATH_GetXPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A20
int PATH_GetYPosition(D2DynamicPathStrc* pPath); // 0x0000000140341A30

static __forceinline int CLIENTS_GetUnitX(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        return pUnit->pDynamicPath ? PATH_GetXPosition(pUnit->pDynamicPath) : 0;
    }
}

static __forceinline int CLIENTS_GetUnitY(const D2UnitStrc* pUnit)
{
    switch (static_cast<int>(pUnit->dwUnitType))
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        return pUnit->pDynamicPath ? PATH_GetYPosition(pUnit->pDynamicPath) : 0;
    }
}

static inline void ACT1Q4_DebugStartedQuest(D2QuestDataStrc* pQuestData)
{
#line 491 "D2Game\\src\\Quests\\a1q4.cpp"
    QUESTS_DebugOutput(pQuestData->pGame, "Started quest", __FILE__, __LINE__);
}

static inline D2BitBufferStrc* GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x00000001405DF990
void ACT1Q4_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act1Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const int nOldLevel = pQuestArg->nOldLevel;
    const int nNewLevel = pQuestArg->nNewLevel;

    if (nNewLevel == 38 && !pQuestDataEx->bCainInTownSpawned && !pQuestDataEx->bCompleted && pQuestData->fState >= 6)
    {
        ACT1Q4_DebugStartedQuest(pQuestData);
#line 918 "D2Game\\src\\Quests\\a1q4.cpp"
        QUESTS_StateDebug(pQuestData, 5, __FILE__, __LINE__);
        pQuestData->nStatusFlags = 0;
        QUESTS_UnitIterate(pQuestData, 4, pQuestArg->pPlayer, ACT1Q4_UnitIterate_StatusCyclerEx, false);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT1Q4_UnitIterate_UpdateQuestStateFlags);
    }

    if (nOldLevel == 1)
    {
        QUESTS_QuickRemovePlayerGUID(pQuestData, pQuestArg);
#line 927 "D2Game\\src\\Quests\\a1q4.cpp"
        QUESTS_FastRemovePlayerGUID((D2QuestGUIDStrc*)pQuestDataEx->pQuestGUID, UNITS_GetUnitId(pQuestArg->pPlayer, __FILE__, __LINE__));

        D2GameStrc* pGame = pQuestArg->pGame;
        D2BitBufferStrc* pQuestFlags = GetQuestFlags(pGame, pQuestArg->pPlayer);
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) == 1)
        {
            return;
        }

        if (pQuestData->fState == 2)
        {
#line 937 "D2Game\\src\\Quests\\a1q4.cpp"
            QUESTS_StateDebug(pQuestData, 3, __FILE__, __LINE__);
        }
    }

    if (nNewLevel == 1)
    {
        if (pQuestDataEx->bCainObjectInitialized)
        {
            D2UnitStrc* pCain = SUNIT_GetServerUnit(pQuestArg->pGame, 2, pQuestDataEx->nCainObjectGUID);
            if (pCain && pQuestDataEx->bCainInTownSpawnPending == 1 && !pQuestDataEx->bCainInTownSpawned)
            {
                const int nY = CLIENTS_GetUnitY(pCain);
                const int nX = CLIENTS_GetUnitX(pCain);
                D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pCain);
                ACT1Q4_SpawnCainInTown(pQuestArg->pGame, pRoom, nX, nY);
            }
        }
    }
    else if (nNewLevel == 40)
    {
        D2GameStrc* pGame = pQuestArg->pGame;
        D2BitBufferStrc* pQuestFlags = GetQuestFlags(pGame, pQuestArg->pPlayer);
        if (QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 0) == 1 || QUESTRECORD_GetQuestState(pQuestFlags, pQuestData->nQuestFilter, 1) == 1)
        {
            return;
        }

        if (!pQuestDataEx->bCompleted && pQuestData->fState < 6)
        {
            ACT1Q4_DebugStartedQuest(pQuestData);
            ACT1Q4_UpdateObjects(pQuestData, false, true);
#line 969 "D2Game\\src\\Quests\\a1q4.cpp"
            QUESTS_StateDebug(pQuestData, 7, __FILE__, __LINE__);
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 5, pQuestArg->pPlayer, ACT1Q4_UnitIterate_StatusCyclerEx, true);
            QUESTS_SetGlobalState(pQuestData->pGame, 4, 13);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, ACT1Q4_UnitIterate_AddPlayerGUIDs);
            pQuestDataEx->nInifussTreeObjectMode = 1;
        }
    }
}
