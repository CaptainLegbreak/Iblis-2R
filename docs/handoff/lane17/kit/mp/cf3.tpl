#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
struct DrlgLevel_140361CF0
{
    char p000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct DrlgRoom_140361CF0
{
    char p00[0x90];
    DrlgLevel_140361CF0* pLevel;            // 0x90
};
struct D2ActiveRoomStrc
{
    char p00[0x18];
    DrlgRoom_140361CF0* pDrlgRoom;          // 0x18
    char p20[0x48];
    void** pClients;                        // 0x68
    unsigned long long nClients;            // 0x70
    char p78[0x28];
    D2SeedStrc tSeed;                       // 0xA0
};
struct SpawnStats_1403619E0
{
    char p000[0x2D0];
    int nSpawned;                           // 0x2D0
};
struct D2GameStrc
{
    char p00[0x104];
    unsigned char nDifficulty;              // 0x104
    char p105;
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0xC9];
    SpawnStats_1403619E0* pLevelStats[1];   // 0x1D0
};
struct MonPlace_1403619E0
{
    char p00[0x1C];
    int nChance;                            // 0x1C
    int nMaxCount;                          // 0x20
    int nRooms;                             // 0x24
    char p28[0x64];
};
struct DataTables_1403619E0
{
    char p0000[0x100];
    MonPlace_1403619E0* pPlaces;            // 0x0100
    int nPlaces;                            // 0x0108
};
struct DataTablesSlot_1403619E0
{
    DataTables_1403619E0* pTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_1403619E0 g_aDataTables[];   // 0x0000000141E14C40
// iblis: differs the same records under the type names this unit uses
struct Record14029FB60
{
    char p00[0xD];
    unsigned char nPlace;                   // 0x0D
    char p0E[0x1E];
    int nDensity[3];                        // 0x2C
    char p38[6];
    unsigned char bSpawns;                  // 0x3E
};
Record14029FB60* sub_000000014029FB60(unsigned char nSlot, int nId);   // 0x000000014029FB60
void sub_00000001403619E0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom);   // 0x00000001403619E0

__forceinline DataTables_1403619E0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
inline MonPlace_1403619E0* GetPlace(unsigned char nVersion, int nPlace)
{
    DataTables_1403619E0* pTables = GetTables(nVersion);
    if (nPlace >= pTables->nPlaces)
        return nullptr;
    return &pTables->pPlaces[nPlace];
}
inline unsigned int RollRandom(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline int GetLevelId(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}
inline D2SeedStrc* GetSeed(D2ActiveRoomStrc* pRoom)
{
    return pRoom ? &pRoom->tSeed : nullptr;
}
struct Span { void** p; unsigned long long n; };
inline unsigned long long GetClientCount(D2ActiveRoomStrc* pRoom)
{
    D2_ASSERT(pRoom);
    {{void** p = pRoom->pClients;
    const unsigned long long nCount = pRoom->nClients;
    for (void** pEnd = p + nCount; p != pEnd; ++p)
        D2_ASSERT(*p);
    return nCount;||void** p = pRoom->pClients;
    const long long nCount = pRoom->nClients;
    for (void** pEnd = p + nCount; p != pEnd; ++p)
        D2_ASSERT(*p != nullptr);
    return nCount;||const Span tSpan = { pRoom->pClients, pRoom->nClients };
    for (void** p = tSpan.p; p != tSpan.p + tSpan.n; ++p)
        D2_ASSERT(*p);
    return tSpan.n;||const Span& tSpan = *reinterpret_cast<const Span*>(&pRoom->pClients);
    for (void** p = tSpan.p, **e = p + tSpan.n; p != e; ++p)
        D2_ASSERT(*p);
    return tSpan.n;}}
}

inline bool IsEmpty(D2ActiveRoomStrc* pRoom) { return GetClientCount(pRoom) == 0; }
inline bool HasClients(D2ActiveRoomStrc* pRoom) { if (GetClientCount(pRoom)) return true; return false; }

// Gives an empty room a chance to get one of its level's special monsters: one room in so many, once per hundred roll,
// up to the level's limit.
// 0x0000000140361CF0
void sub_0000000140361CF0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    const int nLevelId = GetLevelId(pRoom);
    const Record14029FB60* pLevelsTxt = sub_000000014029FB60(pGame->nItemsTxtVersion, nLevelId);
    DataTables_1403619E0* pTables = GetTables(pGame->nItemsTxtVersion);
    const int nPlace = pLevelsTxt->nPlace;
    if (nPlace >= pTables->nPlaces)
        return;
    const MonPlace_1403619E0* pPlace = &pTables->pPlaces[nPlace];
    {{const int nRooms = pPlace->nRooms;
    D2SeedStrc* pSeed = GetSeed(pRoom);
    if (RollRandom(pSeed) & (nRooms - 1))
        return;||D2SeedStrc* pSeed = GetSeed(pRoom);
    if (RollRandom(pSeed) & (pPlace->nRooms - 1))
        return;}}
    if ({{GetClientCount(pRoom)||GetClientCount(pRoom) > 0||0 < GetClientCount(pRoom)||GetClientCount(pRoom) != 0||!IsEmpty(pRoom)||HasClients(pRoom)}})
        return;
    if (!pLevelsTxt->bSpawns)
        return;
    if (!pLevelsTxt->nDensity[pGame->nDifficulty])
        return;
    DataTables_1403619E0* pTables2 = GetTables(pGame->nItemsTxtVersion);
    {{const int nPlace2 = pLevelsTxt->nPlace;||const int nPlace2 = nPlace;}}
    if (nPlace2 >= pTables2->nPlaces)
        return;
    {{const int nRoll = RollRandom(GetSeed(pRoom)) % 100;
    const MonPlace_1403619E0* pPlace2 = &pTables2->pPlaces[nPlace2];
    if (nRoll >= pPlace2->nChance)
        return;||const unsigned int nRoll = RollRandom(pSeed);
    const MonPlace_1403619E0* pPlace2 = &pTables2->pPlaces[nPlace2];
    if (static_cast<int>(nRoll % 100) >= pPlace2->nChance)
        return;||const int nRoll = RollRandom(pSeed) % 100;
    const MonPlace_1403619E0* pPlace2 = &pTables2->pPlaces[nPlace2];
    if (nRoll >= pPlace2->nChance)
        return;}}
    if (pGame->pLevelStats[nLevelId]->nSpawned >= pPlace2->nMaxCount)
        return;
    sub_00000001403619E0(pGame, pRoom);
}
