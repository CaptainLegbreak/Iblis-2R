// Adapted from Iblis-Codex ACT1Q4_CreateCowPortal (1.14d, Source/D2Game/Quests/a1q4.cpp) and D2MOO (MIT). D2R tests
// the game's data set (1: classic) instead of bExpansion and drops the custom-6 player check.
struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2BitBufferStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoords);   // 0x000000014034A040
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int D2GAME_CreatePortalObject(D2GameStrc* pGame, D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY, int nDestLevel, D2UnitStrc** ppSourceUnit, int nObjectId, int bPerm, int nArg10);   // 0x0000000140432CE0
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960
int QUESTS_GetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x0000000140514FD0
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nSize, unsigned int fCollision, D2ActiveRoomStrc** ppRoom, int nId, int nRadius);   // 0x0000000140517F90
void QUESTS_SetGlobalState(D2GameStrc* pGame, int nQuestId, int nState);   // 0x00000001405181C0

static __forceinline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

// 0x00000001405DA2A0
int ACT1Q4_CreateCowPortal(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    D2ActiveRoomStrc* pRoom;
    if (QUESTS_GetGlobalState(pGame, 4, 11))
    {
        goto fail;
    }

    if (!((pGame->nDataSet == 1 && QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pGame, pUnit), 26, 0))
        || (pGame->nDataSet != 1 && QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pGame, pUnit), 40, 0))))
    {
        goto fail;
    }

    pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom || DUNGEON_GetLevelIdFromRoom(pRoom) != 1)
    {
fail:
        SUNIT_AttachSound(pUnit, 21, pUnit);
        return 0;
    }

    D2CoordStrc tCoord;
    D2ActiveRoomStrc* pFreeRoom = nullptr;
    UNITS_GetCoords(pUnit, &tCoord);
    QUESTS_GetFreePosition(pGame, pRoom, &tCoord, 3, 0x400, &pFreeRoom, 4, 100);
    if (pFreeRoom && D2GAME_CreatePortalObject(pGame, pUnit, pFreeRoom, tCoord.nX, tCoord.nY, 39, nullptr, 60, 0, 0))
    {
        QUESTS_SetGlobalState(pGame, 4, 11);
        return 1;
    }

    SUNIT_AttachSound(pUnit, 21, pUnit);
    return 0;
}
