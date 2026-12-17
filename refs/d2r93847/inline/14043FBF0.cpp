// 0x000000014043FBF0  Source/D2Game/Items/Items.cpp
// Adapted from Iblis-Codex D2GAME_DropItemAtUnit (1.14d 0x00559A30): rolls a drop item (a weapon-flagged one for
// quality 4, falling back to D2RCore's weapon picker after 10 tries) or takes the unit's drop item code, finds a
// free spot two subtiles beside the unit and creates the item there, optionally copying the drop record out. D2R
// takes the unit level through an inline helper (asserting the unit at Items.cpp 3428) and finds the spot the way
// ITEMS_DropPlayerEar (0x1404402F0, verified) does.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2SeedStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x1D];
    int bExpansion;                                  // +0x124
    unsigned short wGameFlags;                       // +0x128
};

struct D2CoordStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

struct D2ItemsTxt
{
    char _unk0x000[0xE4];
    unsigned char nBitField1;                        // +0xE4
};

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

D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2GameStrc* SUNIT_GetGameFromUnit(D2UnitStrc* pUnit);   // 0x000000014048FF00
int sub_0000000140508F80(D2GameStrc* pGame, int nLevelId, unsigned char nDifficulty, int bExpansion);   // 0x0000000140508F80
unsigned int sub_000000014034BA00(D2UnitStrc* pUnit);   // 0x000000014034BA00
int sub_0000000140443F40(D2GameStrc* pGame, D2SeedStrc* pSeed, int nLevel, int nItemType, int bIgnoreRarity, int bIsMonster);   // 0x0000000140443F40
int sub_0000000143E2B628_Unknown(D2GameStrc* pGame, D2SeedStrc* pSeed, int nLevel, int nItemType, int bIgnoreRarity);
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int DATATBLS_GetItemIndexFromCode(unsigned int nDataSet, unsigned int nCode);   // 0x0000000140313EF0
void UNITS_GetCoords(D2UnitStrc* pUnit, D2CoordStrc* pCoord);   // 0x000000014034A040
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014038DFB0
D2ActiveRoomStrc* COLLISION_FindFreeSpotWithMaskPair(D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoord, D2CoordStrc* pFrom, int nSize, int nMask, int nMoveMask, int nStep);   // 0x00000001403632F0
// iblis: differs the third argument is a coordinate pointer here (lea r8 of the unit coordinates); the verified definition, a thunk, only passes it on as an int
D2UnitStrc* sub_000000014043CD50(D2GameStrc* pGame, D2ItemDropStrc* pItemDrop, int bApplyExplicit);   // 0x000000014043CD50
// iblis: differs the tree calls this 0xC8-byte record D2ItemGenStrc in the cheat handlers; it is Codex's D2ItemDropStrc (members as 0x14043DAC0 proves them)

static __forceinline D2ActiveRoomStrc* ITEMS_FindDropSpace(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2CoordStrc* pCoords, D2CoordStrc* pResult)
{
    const int nSize = pGame->bExpansion == 0 ? 1 : 3;
    const int nX = pCoords->nX + 2;
    const int nY = pCoords->nY + 3;
    if (COLLISION_GetRoomBySubTileCoordinates(pRoom, nX, nY))
    {
        pResult->nX = nX;
        pResult->nY = nY;
    }
    else
    {
        *pResult = *pCoords;
    }

    return COLLISION_FindFreeSpotWithMaskPair(pRoom, pResult, pCoords, nSize, 0x3E01, 0x801, 1);
}

static inline int ITEMS_GetUnitLevel(D2UnitStrc* pUnit)
{
    const int nUnitType = UNITS_GetUnitType(pUnit);
    if (nUnitType == 1)
    {
        const int nLevel = STATLIST_UnitGetStatValue(pUnit, 12, 0);
        return nLevel > 1 ? nLevel : 1;
    }

    if (nUnitType == 0)
    {
        const int nLevel = STATLIST_GetUnitBaseStat(pUnit, 12, 0);
        return nLevel > 1 ? nLevel : 1;
    }

    if (pUnit)
    {
        const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
        D2GameStrc* pUnitGame = SUNIT_GetGameFromUnit(pUnit);
        const int nLevel = sub_0000000140508F80(pUnitGame, nLevelId, pUnitGame->nDifficulty, pUnitGame->nDataSet != 1);
        return nLevel > 1 ? nLevel : 1;
    }

#line 3428 "D2Game\\src\\Items\\Items.cpp"
    D2_ASSERT(pUnit);
    return 1;
}

// 0x000000014043FBF0
D2UnitStrc* sub_000000014043FBF0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nQuality, int* pItemLevel, D2ItemDropStrc* pItemDrop, int nItemType, int bIgnoreRarity)
{
#line 2882 "D2Game\\src\\Items\\Items.cpp"
    D2_ASSERT(pGame);

    D2SeedStrc* pSeed = UNITS_GetSeed(pUnit);

    int bIsMonster = 0;
    if (pUnit && UNITS_GetUnitType(pUnit) == 1)
    {
        bIsMonster = 1;
    }

    *pItemLevel = ITEMS_GetUnitLevel(pUnit);

    int nItemId;
    const unsigned int dwDropItemCode = sub_000000014034BA00(pUnit);
    if (!dwDropItemCode)
    {
        nItemId = sub_0000000140443F40(pGame, pSeed, *pItemLevel, nItemType, bIgnoreRarity, bIsMonster);
        if (nQuality == 4)
        {
            int nCounter = 0;
            D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(pGame->nDataSet, nItemId);
            while (!pItemsTxtRecord || !(pItemsTxtRecord->nBitField1 & 1))
            {
                if (nCounter > 10)
                {
                    nItemId = sub_0000000143E2B628_Unknown(pGame, pSeed, *pItemLevel, nItemType, bIgnoreRarity);
                }
                else
                {
                    nItemId = sub_0000000140443F40(pGame, pSeed, *pItemLevel, nItemType, bIgnoreRarity, bIsMonster);
                }

                pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(pGame->nDataSet, nItemId);
                ++nCounter;
            }
        }
    }
    else
    {
        nItemId = DATATBLS_GetItemIndexFromCode(pGame->nDataSet, dwDropItemCode);
#line 2921 "D2Game\\src\\Items\\Items.cpp"
        D2_ASSERT(nItemId != -1);
    }

    D2CoordStrc tUnitCoords;
    D2CoordStrc tCoords;
    UNITS_GetCoords(pUnit, &tUnitCoords);
    D2ActiveRoomStrc* pTargetRoom = ITEMS_FindDropSpace(pGame, UNITS_GetRoom(pUnit), &tUnitCoords, &tCoords);
    if (pTargetRoom)
    {
        D2ItemDropStrc itemDrop = {};
        itemDrop.pSeed = nullptr;
        itemDrop.wItemFormat = pGame->wGameFlags;
        itemDrop.nX = tCoords.nX;
        itemDrop.nY = tCoords.nY;
        itemDrop.pRoom = pTargetRoom;
        itemDrop.nQuality = nQuality;
        itemDrop.nItemLvl = *pItemLevel;
        itemDrop.pUnit = pUnit;
        itemDrop.pGame = pGame;
        itemDrop.nId = nItemId;
        itemDrop.nSpawnType = 3;
        itemDrop.wUnitInitFlags = 1;

        D2UnitStrc* pItem = sub_000000014043CD50(pGame, &itemDrop, 0);
        if (pItemDrop)
        {
            *pItemDrop = itemDrop;
        }

        return pItem;
    }

    return nullptr;
}
