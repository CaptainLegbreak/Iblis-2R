#include "D2Assert.h"
struct D2LevelStrc
{
    char unk0x00[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
};
struct D2MonsterRegionStrc
{
    char unk0x00[0x2E0];
    int nTrapVariant;                       // 0x2E0
};
struct D2GameStrc
{
    char unk0x00[0x1D0];
    D2MonsterRegionStrc* pMonReg[256];      // 0x1D0
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc pSeed;                       // 0x28
};
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;
}
inline unsigned int AI_RollUnitSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    unsigned long long nSeed = 0x6AC690C5ull * pUnit->pSeed.nLowSeed + pUnit->pSeed.nHighSeed;
    pUnit->pSeed.nHighSeed = (unsigned int)(nSeed >> 32);
    pUnit->pSeed.nLowSeed = (unsigned int)nSeed;
    return (unsigned int)nSeed;
}

// Which arrow a trap of this area shoots: always the first below level 40, otherwise one of three, rolled once for the area.
// 0x00000001404A9670
int sub_00000001404A9670(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(UNITS_GetRoom(pUnit));
    D2MonsterRegionStrc* pMonsterRegion = pGame->pMonReg[nLevelId];
    if (pMonsterRegion->nTrapVariant < 0)
    {
        if (nLevelId < 40)
            pMonsterRegion->nTrapVariant = 0;
        else
            pMonsterRegion->nTrapVariant = AI_RollUnitSeed(pUnit) % 3;
    }
    return pMonsterRegion->nTrapVariant;
}
