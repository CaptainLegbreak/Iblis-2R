#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2ObjectControlStrc
{
    D2SeedStrc pSeed;                       // 0x00
};
struct D2GameStrc
{
    char unk0x0000[0x21D0];
    D2ObjectControlStrc* pObjectControl;    // 0x21D0
};
struct D2DrlgCoordsStrc
{
    int nSubtileX;                          // 0x00
    int nSubtileY;                          // 0x04
    int nSubtileWidth;                      // 0x08
    int nSubtileHeight;                     // 0x0C
    int nTileXPos;                          // 0x10
    int nTileYPos;                          // 0x14
    int nTileWidth;                         // 0x18
    int nTileHeight;                        // 0x1C
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x80];
    D2DrlgCoordsStrc tCoords;               // 0x80
};
struct ObjectRegion_140328CB0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct D2UnitStrc;
struct PopulateEntry_140328CB0
{
    int bEnabled;                           // 0x00
    D2UnitStrc* (*pfPopulate)(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords); // 0x08
};

extern PopulateEntry_140328CB0 g_0000000141901870[];   // 0x0000000141901870

union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};

__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    D2SeedValue tSeed;
    tSeed.lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nHighSeed = tSeed.nHighSeed;
    pSeed->nLowSeed = tSeed.nLowSeed;
    return pSeed->nLowSeed;
}

__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % static_cast<unsigned int>(nMax);
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
inline void DUNGEON_GetRoomCoordinates(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    *pCoords = pRoom->tCoords;
}

// Sometimes places one of up to seven kinds of objects in a room: the chance grows with how full the region is, the
// flags say which kinds may be placed, and the kind is picked at random.
// 0x0000000140328CB0
D2UnitStrc* sub_0000000140328CB0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, ObjectRegion_140328CB0* pRegion, int nFlags)
{
    if (pRegion->n08 < 10 * pRegion->n0C)
        return nullptr;
    D2SeedStrc* pSeed = &pGame->pObjectControl->pSeed;
    const int nRoll = SEED_RollLimitedRandomNumber(pSeed, 100);
    int nChance = 0;
    if (pRegion->n04 > pRegion->n08 / 2)
        nChance = 5;
    if (pRegion->n04 > pRegion->n08 - pRegion->n08 / 4)
        nChance += 5;
    if (nRoll >= nChance + 12)
        return nullptr;

    D2DrlgCoordsStrc tCoords;
    DUNGEON_GetRoomCoordinates(pRoom, &tCoords);

    int nTypes[7] = {};
    int nCount = 0;
    if (nFlags & 0x01)
        nTypes[nCount++] = 1;
    if (nFlags & 0x02)
        nTypes[nCount++] = 2;
    if (nFlags & 0x04)
        nTypes[nCount++] = 3;
    if (nFlags & 0x08)
        nTypes[nCount++] = 4;
    if (nFlags & 0x10)
        nTypes[nCount++] = 5;
    if (nFlags & 0x20)
        nTypes[nCount++] = 6;
    if (nFlags & 0x40)
        nTypes[nCount++] = 7;
    if (!nCount)
        return nullptr;

    const int nIndex = SEED_RollLimitedRandomNumber(pSeed, nCount);
    if (nIndex >= nCount)
        return nullptr;
    const int nType = nTypes[nIndex];
    if (nType >= nCount)
        return nullptr;
    if (!g_0000000141901870[nType].bEnabled || !g_0000000141901870[nType].pfPopulate)
        return nullptr;
    return g_0000000141901870[nType].pfPopulate(pGame, pRoom, &tCoords);
}
