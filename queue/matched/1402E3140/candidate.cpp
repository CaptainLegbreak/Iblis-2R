#include "D2Assert.h"

// After Iblis-Codex's ITEMS_DropRandomItemNearCoordinates (1.14d 0x00559130, Source/D2Game/ITEMS/Items.cpp), with
// the drop space and item drop record as in queue/matched/1402E5A60.

struct D2SeedStrc { unsigned int nLow, nHigh; };
struct D2CoordStrc { int nX, nY; };
struct D2LevelStrc { char _unk0x000[0x1F8]; int nLevelId; };
struct D2DrlgRoomStrc { char _unk0x00[0x90]; D2LevelStrc* pLevel; };
struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18 (the room's drlg room)
    char _unk0x20[0xA0 - 0x20];
    D2SeedStrc tSeed;                       // 0xA0
};
struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nSlot;                    // 0x104 (the difficulty)
    char _unk0x105;
    unsigned char nVersion;                 // 0x106
    char _unk0x107[0x124 - 0x107];
    int bExpansion;                         // 0x124
    unsigned short wItemFormat;             // 0x128
};
struct D2UnitStrc;

struct D2ItemDropStrc
{
    D2UnitStrc* pUnit;                               // +0x00
    D2SeedStrc* pSeed;                               // +0x08
    D2GameStrc* pGame;                               // +0x10
    int nItemLvl;                                    // +0x18
    char _unk0x1C[0x4];
    int nId;                                         // +0x20
    int nSpawnType;                                  // +0x24
    int nX;                                          // +0x28
    int nY;                                          // +0x2C
    D2ActiveRoomStrc* pRoom;                         // +0x30
    unsigned short wUnitInitFlags;                   // +0x38
    unsigned short wItemFormat;                      // +0x3A
    int bForce;                                      // +0x3C
    int nQuality;                                    // +0x40
    int nQuantity;                                   // +0x44
    int nMinDur;                                     // +0x48
    int nMaxDur;                                     // +0x4C
    int nItemIndex;                                  // +0x50
    unsigned int dwFlags1;                           // +0x54
    unsigned int dwSeed;                             // +0x58
    unsigned int dwItemSeed;                         // +0x5C
    unsigned char eEarLvl;                           // +0x60
    char _unk0x61[0x7];
    char szName[61];                                 // +0x68
    char _unk0xA5[0x1B];
    unsigned int dwFlags2;                           // +0xC0
    char _unk0xC4[0x4];
};

int sub_00000001402EB4E0(D2GameStrc* pGame, int nLevelId, int nLevel);   // 0x00000001402EB4E0
// iblis: differs the same objects under the type names this unit uses
struct D2LevelsTxt { char _unk0x00[0x18]; short wMonLvl[3]; short wMonLvlEx[3]; };
D2LevelsTxt* sub_0000000140257E10(unsigned char nVersion, int nLevelId);   // 0x0000000140257E10
// iblis: differs the same objects under the type names this unit uses
inline int GetLevelMonsterLevel(unsigned char nVersion, int nLevelId, unsigned char nDifficulty, int bExpansion)
{
    if (nDifficulty >= 3)
        return 1;
    D2LevelsTxt* pLevelsTxtRecord = sub_0000000140257E10(nVersion, nLevelId);
    if (!pLevelsTxtRecord)
        return 1;
    if (bExpansion != 0)
        return pLevelsTxtRecord->wMonLvlEx[nDifficulty];
    else
        return pLevelsTxtRecord->wMonLvl[nDifficulty];
}

inline int GetAreaLevel(D2GameStrc* pGame, int nLevelId, unsigned char nDifficulty, int bExpansion)
{
    const int nLevel = GetLevelMonsterLevel(pGame->nVersion, nLevelId, nDifficulty, bExpansion);
    return sub_00000001402EB4E0(pGame, nLevelId, nLevel);
}

// iblis: differs its unit's view of the game; the value it passes on is returned in eax
int sub_00000001402DE460(D2GameStrc* pGame, D2SeedStrc* pSeed, int nItemLevel, int a4, int a5, int a6);   // 0x00000001402DE460
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140255D60
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc*, D2CoordStrc*, D2CoordStrc*, int, unsigned, unsigned, int, int, int);   // 0x0000000140265040
// iblis: differs same registers and layouts; this unit names the room and coordinate types as Iblis-Codex does
D2UnitStrc* D2GAME_CreateItemEx(D2GameStrc* pGame, D2ItemDropStrc* pItemDrop, int a3);   // 0x00000001402E2660

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}


// 0x00000001402E3140
D2UnitStrc* ITEMS_DropRandomItemNearCoordinates(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords)
{
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    int nItemLevel = GetAreaLevel(pGame, nLevelId, pGame->nSlot, pGame->nVersion != 1);
    if (nItemLevel > 1)
    {
        nItemLevel -= 1;
    }

    if (nItemLevel >= 65)
    {
        nItemLevel = 64;
    }

    D2SeedStrc* pSeed = pRoom ? &pRoom->tSeed : nullptr;
    const int nItemId = sub_00000001402DE460(pGame, pSeed, nItemLevel, -1, 0, 0);

    const int nSize = pGame->bExpansion == 0 ? 1 : 3;
    const D2CoordStrc tCoords2 = *pCoords;
    D2CoordStrc tOriginal = tCoords2;
    D2CoordStrc tCoords;
    const int nX = tCoords2.nX + 2;
    const int nY = tCoords2.nY + 3;
    if (COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY))
    {
        tCoords.nX = nX;
        tCoords.nY = nY;
    }
    else
    {
        tCoords = tCoords2;
    }

    D2ActiveRoomStrc* pTargetRoom = FreeCoordinatesImpl(pRoom, &tCoords, &tOriginal, nSize, 0x3E01, 0x801, 1, 50, 1);

    if (!pTargetRoom)
    {
        return nullptr;
    }

    D2ItemDropStrc tItemDrop = {};
    tItemDrop.pUnit = nullptr;
    tItemDrop.pSeed = pSeed;
    tItemDrop.wItemFormat = pGame->wItemFormat;
    tItemDrop.pGame = pGame;
    tItemDrop.nId = nItemId;
    tItemDrop.nSpawnType = 3;
    tItemDrop.nX = tCoords.nX;
    tItemDrop.nY = tCoords.nY;
    tItemDrop.pRoom = pTargetRoom;
    tItemDrop.wUnitInitFlags = 1;
    tItemDrop.nQuality = 0;
    tItemDrop.nItemLvl = nItemLevel;
    return D2GAME_CreateItemEx(pGame, &tItemDrop, 0);
}
