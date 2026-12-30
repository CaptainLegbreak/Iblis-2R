 
#include "D2Assert.h"
#include <string.h>

struct D2SeedStrc
{
    unsigned int nLowSeed;                    // 0x00
    unsigned int nHighSeed;                   // 0x04
};
struct D2ClientStrc;
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x000[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x090
};
struct ClientList_1403168C0
{
    D2ClientStrc** ppData;                  // 0x00
    unsigned long long nSize;               // 0x08

    D2ClientStrc** begin() const { return ppData; }
    D2ClientStrc** end() const { return ppData + nSize; }
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileX;                             // 0x10
    int nTileY;                             // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2ActiveRoomStrc
{
    char unk0x000[0x18];
    D2DrlgRoomStrc* data;                   // 0x018
    char unk0x020[0x68 - 0x20];
    ClientList_1403168C0 tClients;          // 0x068
    char unk0x078[0x80 - 0x78];
    D2DrlgCoordsStrc tCoords;               // 0x080
    D2SeedStrc tSeed;                       // 0x0A0
};
struct D2MonsterRegionStrc
{
    char unk0x000[0x2C4];
    int nWanderers;                         // 0x2C4: the wandering monsters spawned so far
};
struct D2GameStrc
{
    char unk0x0000[0x104];
    unsigned char nSlot;              // 0x0104
    char unk0x0105;
    unsigned char nItemsTxtVersion;         // 0x0106
    char unk0x0107[0x1D0 - 0x107];
    D2MonsterRegionStrc* apRegions[0xACA];  // 0x01D0
};
struct Record14029FB60
{
    char unk0x000[0xD];
    unsigned char nAct;                     // 0x00D
    char unk0x00E[0x24 - 0xE];
    int nUnk24[3];                          // 0x024: for each difficulty
    char unk0x030[0x36 - 0x30];
    unsigned char bWandering;               // 0x036
};
struct Wandering_1403168C0
{
    char unk0x00[0x14];
    int nFirst;                             // 0x14: where the act's monsters begin in the list of all acts
    int nCount;                             // 0x18
    int nChance;                            // 0x1C: out of 100
    int nMost;                              // 0x20
    int nOneIn;                             // 0x24: a power of two
    char unk0x28[0x8C - 0x28];
};
struct D2DataTablesStrc
{
    char unk0x000[0x100];
    Wandering_1403168C0* pActs;        // 0x100
    int actCount;                         // 0x108
    char unk0x10C[0x1060 - 0x10C];
    short* pWanderers;                      // 0x1060: monster ids
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
__forceinline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
__forceinline D2SeedStrc* DUNGEON_GetSeedFromRoom(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? &pRoom->tSeed : nullptr;
}
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long n = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nHighSeed = *(unsigned int*)((char*)&n + 4);
    pSeed->nLowSeed = *(unsigned int*)&n;
    return pSeed->nLowSeed;
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
struct D2UnitStrc;
struct D2RoomCoordListStrc;
struct D2UnkMonCreateStrc
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    D2RoomCoordListStrc* pRoomCoordList;    // 0x10
    int nMonsterId;                         // 0x18
    int nAnimMode;                          // 0x1C
    int nUnitGUID;                          // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nMaxSearchRings;                    // 0x2C
    unsigned short nFlags;                  // 0x30
    void* p38;                              // 0x38

    __forceinline D2UnkMonCreateStrc() : p38(nullptr) {}
};
D2UnitStrc* sub_00000001403E3D80(D2UnkMonCreateStrc* pCreate);   // 0x00000001403E3D80
void sub_00000001403EABE0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nList);   // 0x00000001403EABE0

__forceinline D2UnitStrc* MONSTERSPAWN_SpawnAtUnit(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMonsterId, int nAnimMode, int nMaxSearchRings, unsigned short nFlags)
{
    D2UnkMonCreateStrc tCreate;
    tCreate.nUnitGUID = 0;
    tCreate.nMonsterId = nMonsterId;
    tCreate.nAnimMode = nAnimMode;
    tCreate.pRoom = pRoom;
    tCreate.nMaxSearchRings = nMaxSearchRings;
    tCreate.pGame = pGame;
    tCreate.pRoomCoordList = nullptr;
    tCreate.nFlags = nFlags;
    tCreate.nX = nX;
    tCreate.nY = nY;
    return sub_00000001403E3D80(&tCreate);
}
__forceinline void DUNGEON_GetRoomCoordinates(const D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
__forceinline void MONSTERPLACE_GetSpawnArea(const D2ActiveRoomStrc* pRoom, int* pLeft, int* pTop, int* pWidth, int* pHeight)
{
    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);
    *pLeft = tCoords.nSubtileX + 1;
    *pTop = tCoords.nSubtileY + 1;
    *pWidth = tCoords.nSubtileWidth - 1;
    *pHeight = tCoords.nSubtileHeight - 1;
}
__forceinline bool MONSTERPLACE_FindPlace(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nMonsterId, int* pX, int* pY)
{
    int nLeft;
    int nTop;
    int nWidth;
    int nHeight;
    MONSTERPLACE_GetSpawnArea(pRoom, &nLeft, &nTop, &nWidth, &nHeight);
    D2SeedStrc* pSeed = DUNGEON_GetSeedFromRoom(pRoom);
    bool bFound = false;
    int nX = 0;
    int nY = 0;
    for (int i = 0; i < 20; ++i)
    {
        nX = nLeft + SEED_RollLimitedRandomNumber(pSeed, nWidth);
        nY = nTop + SEED_RollLimitedRandomNumber(pSeed, nHeight);
        if (MONSTERSPAWN_SpawnAtUnit(pGame, pRoom, nX, nY, nMonsterId, 1, -1, 1))
        {
            bFound = true;
            break;
        }
    }
    if (!bFound)
        return false;
    *pX = nX;
    *pY = nY;
    return true;
}

// Spawns one of the act's wandering monsters somewhere in a room and counts it for the room's level.
// 0x00000001403165B0
void sub_00000001403165B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2MonsterRegionStrc* pRegion, Record14029FB60* pLevelRecord)
{
    const unsigned char nAct = pLevelRecord->nAct;
    if (nAct >= DATATBLS_GetDataTables(pGame->nItemsTxtVersion)->actCount)
        return;
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(pGame->nItemsTxtVersion);
    const int nFirst = pDataTables->pActs[nAct].nFirst;
    const int nCount = pDataTables->pActs[nAct].nCount;
    if (!nCount)
        return;
    const int nRoll = SEED_RollLimitedRandomNumber(DUNGEON_GetSeedFromRoom(pRoom), nCount);
    const int nMonsterId = pDataTables->pWanderers[nRoll + nFirst];
    int nX;
    int nY;
    if (!MONSTERPLACE_FindPlace(pGame, pRoom, nMonsterId, &nX, &nY))
        return;
    D2UnitStrc* pMonster = MONSTERSPAWN_SpawnAtUnit(pGame, pRoom, nX, nY, nMonsterId, 1, -1, 0);
    if (!pMonster)
        return;
    sub_00000001403EABE0(pGame, pMonster, nullptr, 8);
    ++pRegion->nWanderers;
}
