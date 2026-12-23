#include "D2Assert.h"

extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct D2GameStrc
{
    char p00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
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
    char p00[0x80];
    D2DrlgCoordsStrc tCoords;               // 0x80
    D2SeedStrc tSeed;                       // 0xA0
};
struct D2UnitStrc;
struct MonPlace_1403619E0
{
    char p00[0x14];
    int nFirst;                             // 0x14
    int nCount;                             // 0x18
    char p1C[0x70];
};
struct DataTables_1403619E0
{
    char p0000[0x100];
    MonPlace_1403619E0* pPlaces;         // 0x0100
    int nPlaces;                            // 0x0108
    char p010C[0xF8C];
    short* pPlaceMonsters;                  // 0x1098
};
struct DataTablesSlot_1403619E0
{
    DataTables_1403619E0* pTables;       // 0x00
    void* pUnused;                          // 0x08
};
extern DataTablesSlot_1403619E0 g_aDataTables[];   // 0x0000000141E14C40
// iblis: differs the same records under the type names this unit uses
struct SpawnStats_1403619E0
{
    char p000[0x2D0];
    int nSpawned;                           // 0x2D0
};
struct SpawnArea_1403619E0
{
    char p00[0xD];
    unsigned char nPlace;                   // 0x0D
};
struct SpawnArgs_140430680
{
    D2GameStrc* pGame;                      // 0x00
    D2ActiveRoomStrc* pRoom;                // 0x08
    void* p10;                              // 0x10
    int nClassId;                           // 0x18
    int nMode;                              // 0x1C
    int n20;                                // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int n2C;                                // 0x2C
    unsigned short nFlags;                  // 0x30
    unsigned short n32;                     // 0x32
    int n34;                                // 0x34
    void* pExtra = nullptr;                 // 0x38
};
D2UnitStrc* Spawn(SpawnArgs_140430680* pArgs);   // 0x000000014042FF30
void sub_0000000140436870(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, int nState);   // 0x0000000140436870

inline DataTables_1403619E0* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}

inline MonPlace_1403619E0* GetPlace(DataTables_1403619E0* pTables, int nPlace)
{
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

inline unsigned long long RollRandom64(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return lSeed;
}

inline unsigned int RollRandom2(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}

inline bool IsPower(int nValue)
{
    return (nValue & (nValue - 1)) == 0;
}

inline unsigned int RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return RollRandom(pSeed) % nMax;
    return RollRandom(pSeed) & (nMax - 1);
}
inline unsigned int RollRandom3(D2SeedStrc* pSeed)
{
    {{const unsigned long long lSeed = pSeed->nHighSeed + static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);||const unsigned long long lSeed = pSeed->nHighSeed + static_cast<unsigned long long>(pSeed->nLowSeed) * 0x6AC690C5;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);||const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ll * pSeed->nLowSeed;
    *reinterpret_cast<unsigned long long*>(pSeed) = lSeed;
    return static_cast<unsigned int>(lSeed);||unsigned long long lSeed = pSeed->nLowSeed;
    lSeed = lSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return pSeed->nLowSeed;}}
}

inline {{int||unsigned int}} RollLimitedOnce(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    {{if ((nMax - 1) & nMax)
        return RollRandom3(pSeed) % nMax;
    return RollRandom3(pSeed) & (nMax - 1);||if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(RollRandom64(pSeed)) % nMax;
    return static_cast<unsigned int>(RollRandom64(pSeed)) & (nMax - 1);||if ((nMax - 1) & nMax)
        return static_cast<unsigned int>(RollRandom64(pSeed)) % nMax;
    return RollRandom64(pSeed) & (nMax - 1);||if ((nMax - 1) & nMax)
        return RollRandom3(pSeed) % static_cast<unsigned int>(nMax);
    else
        return RollRandom3(pSeed) & (nMax - 1);||unsigned int nResult;
    if ((nMax - 1) & nMax)
        nResult = RollRandom3(pSeed) % nMax;
    else
        nResult = RollRandom3(pSeed) & (nMax - 1);
    return nResult;}}
}
inline void GetCoords(D2ActiveRoomStrc* pRoom, D2DrlgCoordsStrc* pCoords)
{
    D2_ASSERT(pCoords);
    if (!pRoom)
    {
        memset(pCoords, 0, sizeof(*pCoords));
        return;
    }
    memcpy(pCoords, &pRoom->tCoords, sizeof(*pCoords));
}
inline D2UnitStrc* SpawnMonster(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nX, int nY, int nClassId, int nMode, int n2C, unsigned short nFlags)
{
    SpawnArgs_140430680 tArgs;
    tArgs.n20 = 0;
    tArgs.nClassId = nClassId;
    tArgs.nMode = nMode;
    tArgs.pRoom = pRoom;
    tArgs.pGame = pGame;
    tArgs.n2C = n2C;
    tArgs.p10 = nullptr;
    tArgs.nFlags = nFlags;
    tArgs.nX = nX;
    tArgs.nY = nY;
    return Spawn(&tArgs);
}

// Puts one monster of the area's group at a random free place of the room.
// 0x00000001403619E0
void sub_00000001403619E0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, SpawnStats_1403619E0* pStats, SpawnArea_1403619E0* pArea)
{
    DataTables_1403619E0* pTables = GetTables(pGame->nItemsTxtVersion);
    const unsigned char nPlace = pArea->nPlace;
    if (nPlace >= pTables->nPlaces)
        return;
    const int nCount = pTables->pPlaces[nPlace].nCount;
    const int nFirst = pTables->pPlaces[nPlace].nFirst;
    if (!nCount)
        return;
    D2SeedStrc* pSeed = pRoom ? &pRoom->tSeed : nullptr;
    const int nMonster = pTables->pPlaceMonsters[{{RollLimitedOnce(pSeed, nCount) + nFirst||nFirst + RollLimitedOnce(pSeed, nCount)||static_cast<int>(RollLimitedOnce(pSeed, nCount) + nFirst)}}];
    D2DrlgCoordsStrc tCoords;
    GetCoords(pRoom, &tCoords);
    const int nLeft = tCoords.nSubtileX + 1;
    const int nTop = tCoords.nSubtileY + 1;
    const int nWidth = tCoords.nSubtileWidth - 1;
    const int nHeight = tCoords.nSubtileHeight - 1;
    for (int i = 0; i < 20; i++)
    {
        const int nX = RollLimited(pSeed, nWidth) + nLeft;
        const int nY = RollLimited(pSeed, nHeight) + nTop;
        SpawnArgs_140430680 tArgs;
{{q:            tArgs.n20 = 0;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.pRoom = pRoom;
            tArgs.pGame = pGame;
            tArgs.n2C = -1;
            tArgs.p10 = nullptr;
            tArgs.nFlags = 1;
            tArgs.nX = nX;
            tArgs.nY = nY;
||            tArgs.n20 = 0;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.pRoom = pRoom;
            tArgs.n2C = -1;
            tArgs.pGame = pGame;
            tArgs.p10 = nullptr;
            tArgs.nFlags = 1;
            tArgs.nX = nX;
            tArgs.nY = nY;
||            tArgs.n2C = -1;
            tArgs.n20 = 0;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.pRoom = pRoom;
            tArgs.pGame = pGame;
            tArgs.p10 = nullptr;
            tArgs.nFlags = 1;
            tArgs.nX = nX;
            tArgs.nY = nY;
||            tArgs.pGame = pGame;
            tArgs.pRoom = pRoom;
            tArgs.p10 = nullptr;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.n20 = 0;
            tArgs.nX = nX;
            tArgs.nY = nY;
            tArgs.n2C = -1;
            tArgs.nFlags = 1;
||            tArgs.n20 = 0;
            tArgs.nMode = 1;
            tArgs.nClassId = nMonster;
            tArgs.pRoom = pRoom;
            tArgs.n2C = -1;
            tArgs.pGame = pGame;
            tArgs.p10 = nullptr;
            tArgs.nX = nX;
            tArgs.nY = nY;
            tArgs.nFlags = 1;
}}        if (Spawn(&tArgs))
        {
            tArgs.pExtra = nullptr;
{{q:            tArgs.n20 = 0;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.pRoom = pRoom;
            tArgs.pGame = pGame;
            tArgs.n2C = -1;
            tArgs.p10 = nullptr;
            tArgs.nFlags = 0;
            tArgs.nX = nX;
            tArgs.nY = nY;
||            tArgs.n20 = 0;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.pRoom = pRoom;
            tArgs.n2C = -1;
            tArgs.pGame = pGame;
            tArgs.p10 = nullptr;
            tArgs.nFlags = 0;
            tArgs.nX = nX;
            tArgs.nY = nY;
||            tArgs.n2C = -1;
            tArgs.n20 = 0;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.pRoom = pRoom;
            tArgs.pGame = pGame;
            tArgs.p10 = nullptr;
            tArgs.nFlags = 0;
            tArgs.nX = nX;
            tArgs.nY = nY;
||            tArgs.pGame = pGame;
            tArgs.pRoom = pRoom;
            tArgs.p10 = nullptr;
            tArgs.nClassId = nMonster;
            tArgs.nMode = 1;
            tArgs.n20 = 0;
            tArgs.nX = nX;
            tArgs.nY = nY;
            tArgs.n2C = -1;
            tArgs.nFlags = 0;
||            tArgs.n20 = 0;
            tArgs.nMode = 1;
            tArgs.nClassId = nMonster;
            tArgs.pRoom = pRoom;
            tArgs.n2C = -1;
            tArgs.pGame = pGame;
            tArgs.p10 = nullptr;
            tArgs.nX = nX;
            tArgs.nY = nY;
            tArgs.nFlags = 0;
}}            D2UnitStrc* pMonster = Spawn(&tArgs);
            if (pMonster)
            {
                sub_0000000140436870(pGame, pMonster, nullptr, 8);
                pStats->nSpawned++;
            }
            return;
        }
    }
}
