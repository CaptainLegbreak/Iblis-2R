#include "D2Assert.h"

// After Iblis-Codex's D2GAME_DropWeapon (1.14d 0x00559630, Source/D2Game/ITEMS/Items.cpp), with
// the drop space and item drop record as in queue/matched/14032ED00.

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
struct D2ItemsTxt_14032CB20
{
    char _unk0x00[0xE4];
    unsigned int dwFlags;                   // 0xE4
};
D2ItemsTxt_14032CB20* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0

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

int sub_0000000140334B10(D2GameStrc* pGame, int nLevelId, int nDifficulty, int bAlternate);   // 0x0000000140334B10
// iblis: differs its unit's view of the game; the value it passes on is returned in eax
int sub_0000000140327480(D2GameStrc* pGame, D2SeedStrc* pSeed, int nItemLevel, int nItemType, int bIgnoreRarity);   // 0x0000000140327480
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014029DA80
D2ActiveRoomStrc* FreeCoordinatesImpl(D2ActiveRoomStrc*, D2CoordStrc*, D2CoordStrc*, int, unsigned, unsigned, int, int, int);   // 0x00000001402ACDB0
// iblis: differs same registers and layouts; this unit names the room and coordinate types as Iblis-Codex does
D2UnitStrc* sub_000000014032B9C0(D2GameStrc* pGame, D2ItemDropStrc* pItemDrop, int a3);   // 0x000000014032B9C0

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}

inline int ITEMS_IsMetalItem(D2GameStrc* pGame, int nItemId)
{
    D2ItemsTxt_14032CB20* pItemsTxtRecord = sub_000000014025BCE0(pGame->nVersion, nItemId);
    D2_ASSERT(pItemsTxtRecord);
    return pItemsTxtRecord->dwFlags & 2;
}

inline D2ActiveRoomStrc* DropSpace(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pResult)
{
    D2CoordStrc tOriginal = *pCoords;
    const int nSize = pGame->bExpansion == 0 ? 1 : 3;
    const int nX = tOriginal.nX + 2;
    const int nY = tOriginal.nY + 3;
    if (COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY))
    {
        pResult->nX = nX;
        pResult->nY = nY;
    }
    else
    {
        *pResult = tOriginal;
    }
    return FreeCoordinatesImpl(pRoom, pResult, &tOriginal, nSize, 0x3E01, 0x801, 1, 50, 1);
}

// 0x000000014032CB20
D2UnitStrc* D2GAME_DropWeapon(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, int nItemType, int bIgnoreRarity, D2UnitStrc* pUnit)
{
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    int nItemLevel = sub_0000000140334B10(pGame, nLevelId, pGame->nSlot, pGame->nVersion != 1);
    if (nItemLevel > 1)
    {
        nItemLevel -= 1;
    }

    D2SeedStrc* pSeed = pRoom ? &pRoom->tSeed : nullptr;

    int nItemId = -1;
    for (int i = 0; i < 6; ++i)
    {
        nItemId = sub_0000000140327480(pGame, pSeed, nItemLevel, -1, 0);
        if (nItemId >= 0 && ITEMS_IsMetalItem(pGame, nItemId))
        {
            break;
        }
    }

    if (nItemId < 0)
    {
        return nullptr;
    }


    D2CoordStrc tCoords;
    D2ActiveRoomStrc* pTargetRoom = DropSpace(pGame, pRoom, pCoords, &tCoords);
    if (!pTargetRoom)
    {
        return nullptr;
    }

    D2ItemDropStrc tItemDrop = {};
    tItemDrop.pUnit = pUnit;
    tItemDrop.pSeed = pSeed;
    tItemDrop.wItemFormat = pGame->wItemFormat;
    tItemDrop.dwFlags2 |= 0x40;
    tItemDrop.pGame = pGame;
    tItemDrop.nId = nItemId;
    tItemDrop.nSpawnType = 3;
    tItemDrop.nX = tCoords.nX;
    tItemDrop.nY = tCoords.nY;
    tItemDrop.pRoom = pTargetRoom;
    tItemDrop.wUnitInitFlags = 1;
    tItemDrop.nQuality = 0;
    tItemDrop.nItemLvl = nItemLevel;
    return sub_000000014032B9C0(pGame, &tItemDrop, 0);
}
