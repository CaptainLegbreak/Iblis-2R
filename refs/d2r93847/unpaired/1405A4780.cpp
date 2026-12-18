// 0x00000001405A4780  Source/D2Game/Quests/a2q4.cpp
// Adapted from Iblis-Codex ACT2Q4_Callback03_ChangedLevel (1.14d, Source/D2Game/Quests/a2q4.cpp) and D2MOO (MIT):
// Arcane Sanctuary level changes: entering the sanctuary (74) advances the quest, the palace cellar (50) sets the
// harem flags, and leaving Lut Gholein (40) retires the street Jerhyn and spawns the palace one.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2MonsterInteractStrc;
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
    int nOldLevel;                                   // +0x28
    int _unk0x2C;
    int nNewLevel;                                   // +0x30
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2QuestGUIDStrc
{
    int nPlayerGUIDs[32];
};

struct D2Act2Quest4Strc
{
    char _unk0x00[0x10];
    unsigned char bJerhynStartInitialized;           // +0x10
    unsigned char bJerhynPalaceInitialized;          // +0x11
    char _unk0x12[0x3];
    unsigned char bHaremBlockerInitialized;          // +0x15
    char _unk0x16[0x26];
    int nHaremBlockerGUID;                           // +0x3C
    int nJerhynGUID;                                 // +0x40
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
    D2Act2Quest4Strc tQuestDataEx;                   // +0x20
    char _unk0x64[0x184];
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

D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
D2MonsterInteractStrc* sub_00000001405448B0(D2UnitStrc* pNpc, unsigned int nPlayerGUID);   // 0x00000001405448B0
void sub_0000000140545800(D2UnitStrc* pNpc, bool bAdjacent);   // 0x0000000140545800
void sub_00000001404045E0(D2UnitStrc* pUnit, D2GameStrc* pGame);   // 0x00000001404045E0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
void ACT2Q4_InitializeJerhynMonster(D2QuestDataStrc* pQuestData, D2UnitStrc* pObject, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords);   // 0x00000001405A1370
void QUESTS_QuickRemovePlayerGUID(D2QuestDataStrc* pQuest, D2QuestArgStrc* pQuestArg);   // 0x0000000140518420
int sub_00000001405A7190(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A7190
int sub_00000001405A4CF0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001405A4CF0

inline D2BitBufferStrc* QUESTS_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x00000001405A4780
void ACT2Q4_Callback03_ChangedLevel(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act2Quest4Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const int nOldLevel = pQuestArg->nOldLevel;
    const int nNewLevel = pQuestArg->nNewLevel;
    if (nNewLevel == 74)
    {
        bool bChanged = false;
        if (pQuestData->fState < 4)
        {
            bChanged = true;
            QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a2q4.cpp", 556);
        }

        if (pQuestData->fLastState < 4)
        {
            pQuestData->nStatusFlags = 0;
            QUESTS_UnitIterate(pQuestData, 4, nullptr, sub_00000001405A7190, true);
        }
        else if (!bChanged)
        {
            return;
        }

        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405A4CF0);
        return;
    }

    if (nNewLevel == 50)
    {
        QUESTRECORD_SetQuestState(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer), 12, 8);
        QUESTRECORD_SetQuestState(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer), 12, 7);
    }

    if (nOldLevel != 40)
    {
        return;
    }

    if (pQuestDataEx->bJerhynStartInitialized == 1)
    {
        D2UnitStrc* pUnit = SUNIT_GetServerUnit(pQuestData->pGame, 1, pQuestDataEx->nJerhynGUID);
        if (pUnit)
        {
            D2MonsterInteractStrc* pInteract = sub_00000001405448B0(pUnit, 0xFFFFFFFF);
            sub_0000000140545800(pUnit, true);
            if (pInteract)
            {
                return;
            }

            sub_00000001404045E0(pUnit, pQuestData->pGame);
        }

        pQuestDataEx->bJerhynStartInitialized = 0;
    }

    if (!pQuestDataEx->bJerhynPalaceInitialized && pQuestDataEx->bHaremBlockerInitialized)
    {
        D2UnitStrc* pObject = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nHaremBlockerGUID);
        if (pObject)
        {
            D2CoordStrc tCoords;
            UNITS_GetCoords(pObject, &tCoords);
            ACT2Q4_InitializeJerhynMonster(pQuestData, pObject, UNITS_GetRoom(pObject), &tCoords);
        }
    }

    QUESTS_QuickRemovePlayerGUID(pQuestData, pQuestArg);
    D2BitBufferStrc* pQuestFlags = QUESTS_GetQuestFlags(pQuestArg->pGame, pQuestArg->pPlayer);
    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 0) == 1)
    {
        return;
    }

    if (QUESTRECORD_GetQuestState(pQuestFlags, 12, 1) == 1)
    {
        return;
    }

    if (pQuestData->fState == 3)
    {
        QUESTS_StateDebug(pQuestData, 4, "D2Game\\src\\Quests\\a2q4.cpp", 623);
        SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001405A4CF0);
    }
}
