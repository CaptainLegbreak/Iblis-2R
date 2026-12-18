// 0x00000001405DCAA0  Source/D2Game/Quests/a1q4.cpp
// Adapted from Iblis-Codex ACT1Q4_SpawnCainInTown (1.14d, Source/D2Game/Quests/a1q4.cpp) and D2MOO (MIT): puts the
// rescued Cain into town, searching outward for a free position and falling back to the given one.
struct D2GameStrc;
struct D2ActiveRoomStrc;

struct D2UnitStrc
{
    char _unk0x000[0x124];
    unsigned int dwUpdateFlags;                      // +0x124
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2DrlgCoordsStrc
{
    int nSubtileX;                                   // +0x00
    int nSubtileY;                                   // +0x04
    int nSubtileWidth;                               // +0x08
    int nSubtileHeight;                              // +0x0C
    int nTileXPos;                                   // +0x10
    int nTileYPos;                                   // +0x14
    int nTileWidth;                                  // +0x18
    int nTileHeight;                                 // +0x1C
};

struct D2Act1Quest4Strc
{
    char _unk0x00[0x51];
    unsigned char bCainInTownSpawned;                // +0x51
    unsigned char bCainInTownSpawnPending;           // +0x52
    char _unk0x53[0x19];
    int nCainMonsterInTownGUID;                      // +0x6C
};

struct D2QuestDataStrc
{
    char _unk0x00[0x20];
    D2Act1Quest4Strc tQuestDataEx;                   // +0x20
};

D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nQuestId);   // 0x0000000140518220
void sub_00000001402EFB40(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords);   // 0x00000001402EFB40
void QUESTS_GetFreePosition(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, unsigned int nSize, unsigned int fCollision, D2ActiveRoomStrc** ppRoom, int nId, int nRadius);   // 0x0000000140517F90
D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, short nFlags);   // 0x0000000140492CF0
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330

// 0x00000001405DCAA0
void ACT1Q4_SpawnCainInTown(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pGame, 4);
    if (!pQuestData)
    {
        return;
    }

    D2ActiveRoomStrc* pFreeRoom = pRoom;
    D2DrlgCoordsStrc pRoomCoord;
    sub_00000001402EFB40(pRoom, &pRoomCoord);
    D2CoordStrc pCoord;
    pCoord.nX = nX;
    pCoord.nY = nY;
    int nCounter = 0;
    while (pCoord.nX < pRoomCoord.nSubtileX || pCoord.nY < pRoomCoord.nSubtileY
        || pCoord.nX >= pRoomCoord.nSubtileWidth + pRoomCoord.nSubtileX - 1 || pCoord.nY >= pRoomCoord.nSubtileHeight + pRoomCoord.nSubtileY - 1)
    {
        ++nCounter;
        ++pCoord.nX;
        ++pCoord.nY;
        if (nCounter > 20)
        {
            pCoord.nX = nY;
            break;
        }
    }

    QUESTS_GetFreePosition(pGame, pRoom, &pCoord, 2, 0x100, &pFreeRoom, 1, 100);
    if (!pFreeRoom)
    {
        pFreeRoom = pRoom;
        pCoord.nX = nX;
        pCoord.nY = nY;
    }

    D2UnitStrc* pCain = SpawnMonster(pGame, pFreeRoom, pCoord.nX, pCoord.nY, 265, 1, 5, 0);
    if (!pCain)
    {
        nCounter = 0;
        do
        {
            ++pCoord.nX;
            ++pCoord.nY;
            pFreeRoom = COLLISION_GetRoomBySubTileCoordinates(pFreeRoom, pCoord.nX, pCoord.nY);
            if (!pFreeRoom)
            {
                pFreeRoom = pRoom;
                pCoord.nX = nX;
                pCoord.nY = nY;
            }

            QUESTS_GetFreePosition(pGame, pFreeRoom, &pCoord, 2, 0x100, &pFreeRoom, 2, 100);
            if (!pFreeRoom)
            {
                pFreeRoom = pRoom;
                pCoord.nX = nX;
                pCoord.nY = nY;
            }

            ++nCounter;
            pCain = SpawnMonster(pGame, pFreeRoom, pCoord.nX, pCoord.nY, 265, 1, 10, 0);
            if (pCain)
            {
                break;
            }
        }
        while (nCounter < 20);

        if (!pCain)
        {
            pCain = SpawnMonster(pGame, pRoom, nX, nY, 265, 1, 15, 0);
            if (!pCain)
            {
                return;
            }
        }
    }

    pCain->dwUpdateFlags |= 0x3000000;
    pQuestData->tQuestDataEx.bCainInTownSpawned = 1;
    pQuestData->tQuestDataEx.bCainInTownSpawnPending = 0;
    pQuestData->tQuestDataEx.nCainMonsterInTownGUID = UNITS_GetUnitId(pCain, "D2Game\\src\\Quests\\a1q4.cpp", 616);
}
