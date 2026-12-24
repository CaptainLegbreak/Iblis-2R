#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2GameStrc
{
    char unk0x0000[0x106];
    uint8_t nItemsTxtVersion;               // 0x0106
    char unk0x0107[0x21D0 - 0x107];
    D2SeedStrc* pSeed;                      // 0x21D0
};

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

struct D2ActiveRoomStrc
{
    char unk0x000[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // 0x018
};

unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x0000000140212520
void* sub_000000014032B170(int n1, int n2, int n3, int n4, void* pGame, void* p6, short n7, int n8, int n9, void* p10);   // 0x000000014032B170

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom)
{
    if (!pRoom)
        return 0;
    return pRoom->pDrlgRoom->pLevel->nLevelId;
}

inline unsigned int RollB(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int RollC(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return pSeed->nLowSeed;
}
inline unsigned int RollD(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return pSeed->nLowSeed;
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int Pick(D2SeedStrc* pSeed, const int (&aIds)[N])
{
    return aIds[F(pSeed) % N];
}

template <unsigned int (*F)(D2SeedStrc*), int N>
inline int PickG(D2GameStrc* pGame, const int (&aIds)[N])
{
    return aIds[F(pGame->pSeed) % N];
}

template <int N>
inline int At(const int (&aIds)[N], unsigned int n)
{
    return aIds[n % N];
}

template <unsigned int (*F)(D2SeedStrc*), int N>
inline int PickI(D2SeedStrc* pSeed, const int (&aIds)[N])
{
    const int nIndex = F(pSeed) % N;
    return aIds[nIndex];
}

struct Hold
{
    int v;
    Hold(int p) : v(p) {}
};

struct D2CoordStrc
{
    int nX;
    int nY;
};

inline unsigned int RollA(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int RollE(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int RollF(D2SeedStrc* pSeed)
{
    const unsigned int nLow = pSeed->nLowSeed;
    const unsigned int nHigh = pSeed->nHighSeed;
    const unsigned long long lSeed = nHigh + 0x6AC690C5ull * nLow;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int RollG(D2SeedStrc& tSeed)
{
    const unsigned long long lSeed = tSeed.nHighSeed + 0x6AC690C5ull * tSeed.nLowSeed;
    tSeed.nLowSeed = static_cast<unsigned int>(lSeed);
    tSeed.nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int RollH(D2SeedStrc* const* ppSeed)
{
    return RollA(*ppSeed);
}
inline D2SeedStrc* SeedOf(D2GameStrc* pGame)
{
    return pGame->pSeed;
}
inline unsigned int RollK(D2GameStrc* pGame)
{
    return RollA(pGame->pSeed);
}
struct SpawnInfo
{
    int nX;
    int nY;
    D2GameStrc* pGame;
    D2ActiveRoomStrc* pRoom;
};
inline void Spawn(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nId, int nX, int nY)
{
    D2_ASSERT(pRoom);
    sub_000000014032B170(2, nId, nX, nY, pGame, pRoom, 1, 0, 0, nullptr);
}
inline void SpawnC(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nId, const D2CoordStrc& tCoord)
{
    D2_ASSERT(pRoom);
    sub_000000014032B170(2, nId, tCoord.nX, tCoord.nY, pGame, pRoom, 1, 0, 0, nullptr);
}
inline void SpawnI(int nId, const SpawnInfo& t)
{
    D2_ASSERT(t.pRoom);
    sub_000000014032B170(2, nId, t.nX, t.nY, t.pGame, t.pRoom, 1, 0, 0, nullptr);
}
inline void SpawnP(int nId, const SpawnInfo* p)
{
    SpawnI(nId, *p);
}

inline unsigned long long RollL(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}
inline unsigned int RollM(D2SeedStrc* pSeed)
{
    const D2SeedStrc t = *pSeed;
    const unsigned long long lSeed = t.nHighSeed + 0x6AC690C5ull * t.nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int RollN(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    D2SeedStrc t = { static_cast<unsigned int>(lSeed), static_cast<unsigned int>(lSeed >> 32) };
    *pSeed = t;
    return pSeed->nLowSeed;
}
inline unsigned int RollO(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    const unsigned int nLow = static_cast<unsigned int>(lSeed);
    const unsigned int nHigh = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = nLow;
    pSeed->nHighSeed = nHigh;
    return nLow;
}
inline unsigned int RollP(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    const unsigned int nLow = static_cast<unsigned int>(lSeed);
    const unsigned int nHigh = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nHighSeed = nHigh;
    pSeed->nLowSeed = nLow;
    return nLow;
}
inline unsigned int RollQ(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nLowSeed;
    lSeed *= 0x6AC690C5ull;
    lSeed += pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}
inline unsigned int RollR(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed & 0xFFFFFFFF);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed / 0x100000000ull);
    return pSeed->nLowSeed;
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int IndexA(D2SeedStrc* pSeed)
{
    return F(pSeed) % N;
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int IndexB(D2SeedStrc* pSeed)
{
    return F(pSeed) & (N - 1);
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int IndexC(D2SeedStrc* pSeed)
{
    const int n = F(pSeed) % N;
    return n;
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int IndexD(D2SeedStrc* pSeed)
{
    F(pSeed);
    return pSeed->nLowSeed % N;
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int IndexE(D2SeedStrc* pSeed)
{
    F(pSeed);
    return pSeed->nLowSeed & (N - 1);
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int IndexF(D2SeedStrc* pSeed)
{
    int n = 0;
    if (N > 0)
    {
        if ((N - 1) & N)
            n = F(pSeed) % N;
        else
            n = F(pSeed) & (N - 1);
    }
    return n;
}
template <unsigned int (*F)(D2SeedStrc*), int N>
inline int IndexG(D2SeedStrc* pSeed)
{
    const unsigned long long l = F(pSeed);
    return static_cast<int>(l % N);
}

__forceinline int Choose(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom)
{
    const uint8_t nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    D2SeedStrc* pSeed = pGame->pSeed;
    int nId;
    switch (nAct)
    {
    case 1:
        if (nLevelId == 0x4A)
        {
            const int aIds[4] = { 0x183, 0x185, 0x186, 0x187 };
            nId = Pick<RollD>(pSeed, aIds);
        }
        else
        {
            const int aIds[2] = { 0x57, 0x58 };
            nId = Pick<RollD>(pSeed, aIds);
        }
        break;
    case 2:
    {
        const unsigned long long nRoll = RollP(pSeed);
        if (nLevelId == 0x53)
        {
            const int aIds[4] = { 0x149, 0x14A, 0x14B, 0x14C };
            nId = aIds[nRoll & 3];
        }
        else
        {
            const int aIds[2] = { 0xB5, 0xB7 };
            nId = aIds[nRoll & 1];
        }
        break;
    }
    case 0:
    default:
        {
            const int aIds[13] = { 5, 6, 0x8B, 0x8C, 0x8D, 0x90, 0xB0, 0xB1, 0xC6, 0xF0, 0xF1, 0xF2, 0xF3 };
            nId = PickI<SEED_RollRandomNumber>(pSeed, aIds);
        }
        break;
    }
    return nId;
}

__forceinline int ChooseO(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nObjectId)
{
    const uint8_t nAct = DATATBLS_GetActFromLevel(pGame->nItemsTxtVersion, DUNGEON_GetLevelIdFromRoom(pRoom));
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    D2SeedStrc* pSeed = pGame->pSeed;
    int nId;
    switch (nAct)
    {
    case 1:
        if (nLevelId == 0x4A)
        {
            const int aIds[4] = { 0x183, 0x185, 0x186, 0x187 };
            nId = Pick<RollD>(pSeed, aIds);
        }
        else
        {
            const int aIds[2] = { 0x57, 0x58 };
            nId = Pick<RollD>(pSeed, aIds);
        }
        break;
    case 2:
    {
        const unsigned long long nRoll = RollP(pSeed);
        if (nLevelId == 0x53)
        {
            const int aIds[4] = { 0x149, 0x14A, 0x14B, 0x14C };
            nId = aIds[nRoll & 3];
        }
        else
        {
            const int aIds[2] = { 0xB5, 0xB7 };
            nId = aIds[nRoll & 1];
        }
        break;
    }
    case 0:
    default:
        {
            const int aIds[13] = { 5, 6, 0x8B, 0x8C, 0x8D, 0x90, 0xB0, 0xB1, 0xC6, 0xF0, 0xF1, 0xF2, 0xF3 };
            nId = PickI<SEED_RollRandomNumber>(pSeed, aIds);
        }
        break;
    }
    if (nObjectId == 0x173)
        nId = 0x173;
    return nId;
}

// Puts one of the act's objects into a room; the two special levels have their own.
// 0x0000000140322E30
void sub_0000000140322E30(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, int nObjectId, int nX, int nY)
{
    int nId = Choose(pGame, pRoom);
    if (nObjectId == 0x173)
        nId = nObjectId;
    Spawn(pGame, pRoom, nId, nX, nY);
}
