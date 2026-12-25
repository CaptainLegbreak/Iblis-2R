#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2MissileDataStrc
{
    char unk0x00[0x10];
    short nTotalFrames;                     // 0x10
    char unk0x12[2];
    float fTotalFrames;                     // 0x14
};

struct D2PathPointStrc
{
    uint16_t X;                             // 0x00
    uint16_t Y;                             // 0x02
};

struct D2DynamicPathStrc
{
    uint16_t unk0x00;                       // 0x000
    uint16_t nX;                            // 0x002
    uint16_t unk0x04;                       // 0x004
    uint16_t nY;                            // 0x006
    char unk0x08[0x34 - 0x08];
    int dwPathPoints;                       // 0x034
    char unk0x38[0x48 - 0x38];
    unsigned int dwFlags;                   // 0x048
    char unk0x4C[0x50 - 0x4C];
    int dwPathType;                         // 0x050
    int dwPrevPathType;                     // 0x054
    char unk0x58[0xBC - 0x58];
    uint8_t nDist;                          // 0x0BC
    uint8_t nDistMax;                       // 0x0BD
    char unk0xBE[0xC4 - 0xBE];
    int nCurrentPoint;                      // 0x0C4
    D2PathPointStrc aPathPoints[77];        // 0x0C8
};

struct D2StaticPathStrc
{
    void* pRoom;                            // 0x00
    char unk0x08[8];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x004[0x10 - 0x04];
    D2MissileDataStrc* pMissileData;        // 0x010
    char unk0x018[0x28 - 0x18];
    D2SeedStrc tSeed;                       // 0x028
    char unk0x030[0x38 - 0x30];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;
    };
};

extern const uint8_t g_000000014163C870[64];   // 0x000000014163C870
extern const int g_000000014171C758[50];   // 0x000000014171C758
extern const int g_000000014171C820[50];   // 0x000000014171C820
int sub_0000000140236C40(D2UnitStrc* pUnit);   // 0x0000000140236C40
int sub_0000000140236BE0(D2UnitStrc* pUnit);   // 0x0000000140236BE0
unsigned char sub_000000014023A290(D2UnitStrc* unit, int targetX, int targetY);   // 0x000000014023A290

__forceinline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

__forceinline void SEED_Init(D2SeedStrc* pSeed, unsigned int nSeed)
{
    pSeed->nLowSeed = nSeed;
    pSeed->nHighSeed = 666;
}

__forceinline unsigned int SEED_Limit(D2SeedStrc* pSeed, unsigned int nMax)
{
    return static_cast<unsigned int>(SEED_Roll(pSeed)) % nMax;
}

__forceinline int GetTurn(struct D2SeedStrc* pUnit)
{
    return SEED_Limit(pUnit, 3) + 2;
}

__forceinline int RandRange(D2SeedStrc* pSeed, int nMin, int nMax)
{
    return nMin + SEED_Limit(pSeed, nMax - nMin + 1);
}

__forceinline uint8_t GetTableIndex(uint8_t nDirection)
{
    return g_000000014163C870[nDirection & 0x3F];
}

inline int UNITS_GetX(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nX;
        return 0;
    }
}

inline int UNITS_GetY(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->nY;
        return 0;
    }
}

__forceinline D2MissileDataStrc* MISSILE_GetData(D2UnitStrc* pMissile)
{
    return pMissile && pMissile->dwUnitType == 3 ? pMissile->pMissileData : nullptr;
}

__forceinline int MISSILE_GetTotalFrames(D2UnitStrc* pMissile)
{
    if (pMissile->dwUnitType == 3)
    {
        if (!pMissile->pMissileData)
            return 0;
        return pMissile->pMissileData->nTotalFrames;
    }
    return 0;
}

__forceinline void MISSILE_SetTotalFrames(D2UnitStrc* pMissile, int nFrames)
{
    if (D2MissileDataStrc* pData = MISSILE_GetData(pMissile))
        pData->nTotalFrames = nFrames;
}

__forceinline void MISSILE_SetFrames(D2UnitStrc* pMissile, float fFrames)
{
    if (pMissile->dwUnitType == 3 && pMissile->pMissileData)
        pMissile->pMissileData->fTotalFrames = fFrames;
}

__forceinline D2DynamicPathStrc* UNITS_GetPath(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->pDynamicPath;
}

__forceinline int MinInt(unsigned int a, unsigned int b)
{
    return a >= b ? b : a;
}

__forceinline uint8_t Min(uint8_t a, uint8_t b)
{
    return b <= a ? b : a;
}

// Lays a winding path out for a missile: every step turns two to four of the 64 directions, and every fifteenth step the
// turn changes sides.
// 0x0000000140294D60
void sub_0000000140294D60(D2UnitStrc* pMissile, int nSeed)
{
    if (!pMissile)
        return;
    int nPoints = MISSILE_GetTotalFrames(pMissile);
    if (nPoints >= 78)
    {
        MISSILE_SetTotalFrames(pMissile, 77);
        nPoints = 77;
        MISSILE_SetFrames(pMissile, 3080.0f);
    }
    D2DynamicPathStrc* pPath = UNITS_GetPath(pMissile);
    SEED_Init(&pMissile->tSeed, nSeed);
    pPath->dwFlags &= 0xFFFE00FF;
    pPath->dwFlags |= 0x60000;
    pPath->dwPathType = 10;
    pPath->nCurrentPoint = 0;
    D2_ASSERT(pPath->dwPrevPathType != 11);
    D2_ASSERT(pPath->dwPrevPathType != 8);
    uint8_t nDist = nPoints;
    if (nDist >= 77)
        nDist = 77;
    pPath->nDistMax = nDist;
    pPath->nDist = nDist;
    D2PathPointStrc* pPoint = pPath->aPathPoints;
    int nX = UNITS_GetX(pMissile);
    int nY = UNITS_GetY(pMissile);
    const int nTargetY = sub_0000000140236C40(pMissile);
    const int nTargetX = sub_0000000140236BE0(pMissile);
    unsigned int nDirection = sub_000000014023A290(pMissile, nTargetX, nTargetY);
    int nSign = 2 * (SEED_Roll(&pMissile->tSeed) & 1) - 1;
    int nTurn = GetTurn(&pMissile->tSeed);
    for (int i = 0; i < nPoints; ++i, ++pPoint)
    {
        nDirection += nSign * nTurn;
        const uint8_t nIndex = g_000000014163C870[static_cast<uint8_t>(nDirection) & 0x3F];
        nX += g_000000014171C758[nIndex];
        nY += g_000000014171C820[nIndex];
        pPoint->X = nX;
        pPoint->Y = nY;
        if (i % 15u == 0)
        {
            nSign = -nSign;
            nTurn = GetTurn(&pMissile->tSeed);
        }
    }
    pPath->dwPathPoints = nPoints > 77 ? 77 : nPoints;
}
