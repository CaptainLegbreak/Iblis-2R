// Spawns one of a level's random monsters at a spot in a room: rolls a start index with the room's seed, walks the
// level record's monster list for the first that is allowed (monstats flag 1 clear), and spawns it there.
#include "D2Assert.h"

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct D2DrlgLevelStrc
{
    char unk0x000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char unk0x00[0x18];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0xA0 - 0x20];
    D2SeedStrc tSeed;                       // 0xA0
};
struct D2LevelsMonTxt_1404313D0
{
    char unk0x00[0x43];
    unsigned char nNumMon;                  // 0x43
    short unk0x44;                          // 0x44
    short wMon[0xA7];                       // 0x46
};
struct D2MonStatsTxt_1404313D0
{
    char unk0x00[0x3C];
    unsigned char nFlags;                   // 0x3C
};
struct D2UnitStrc;

struct D2MonSpawnParams_1404313D0
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* pUnused10;                        // 0x10
    int nMonsterId;                         // 0x18
    int nMode;                              // 0x1C
    int nUnk20;                             // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nUnk2C;                             // 0x2C
    short nFlags;                           // 0x30
    void* pUnused38;                        // 0x38
};

D2LevelsMonTxt_1404313D0* sub_000000014029FB60(unsigned char nSlot, int nId);   // 0x000000014029FB60
// iblis: differs the same record, seen through the type this unit names
D2MonStatsTxt_1404313D0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
// iblis: differs the same record, seen through the type this unit names
D2UnitStrc* sub_000000014042FF30(D2MonSpawnParams_1404313D0* pParams);   // 0x000000014042FF30
// iblis: differs the same spawn arguments and result, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them.
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = (unsigned int)lSeed;

    return (unsigned int)lSeed;
}
__forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if (nMax & (nMax - 1))
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}
inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->data->pLevel->nLevelId;

}
inline D2SeedStrc* DUNGEON_GetRoomSeed(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? &pRoom->tSeed : nullptr;
}

// 0x00000001404313D0
int sub_00000001404313D0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    D2LevelsMonTxt_1404313D0* pRecord = sub_000000014029FB60(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
    D2_ASSERT(pRecord->nNumMon);
    int nIndex = SEED_RollLimitedRandomNumber(DUNGEON_GetRoomSeed(pRoom), pRecord->nNumMon);
    int i = 0;
    short nMonsterId = -1;
    for (; i < pRecord->nNumMon; ++i)
    {
        ++nIndex;
        if (nIndex >= pRecord->nNumMon)
            nIndex = 0;
        nMonsterId = pRecord->wMon[nIndex];
        if (sub_000000014006CAE0(pGame->nItemsTxtVersion, nMonsterId)->nFlags & 1)
            break;
    }


    if (nMonsterId == -1)
        return 0;

    D2_ASSERT(i < pRecord->nNumMon);

    D2MonSpawnParams_1404313D0 tParams;
    tParams.pUnused38 = nullptr;
    tParams.nMode = 1;
    tParams.nMonsterId = nMonsterId;
    tParams.nUnk20 = 0;
    tParams.pRoom = pRoom;
    tParams.nUnk2C = 5;
    tParams.pGame = pGame;
    tParams.pUnused10 = nullptr;
    tParams.nFlags = 0;
    tParams.nX = nX;
    tParams.nY = nY;
    if (!sub_000000014042FF30(&tParams))
        return 0;
    return 1;
}
