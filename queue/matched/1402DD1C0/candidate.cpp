#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Path
{
    char unk0x00[0x10];
    unsigned short nTargetX;                // 0x10
    char unk0x12[0x48 - 0x12];
    unsigned int dwFlags;                   // 0x48
    char unk0x4C[4];
    int nType;                              // 0x50
    int nPrevType;                          // 0x54
    char unk0x58[0xBC - 0x58];
    uint8_t nMaxDistance;                   // 0xBC
    uint8_t nDistance;                      // 0xBD
    char unk0xBE[6];
    int nDirection;                         // 0xC4
};

struct MissileData
{
    char unk0x00[0x10];
    short nRange;                           // 0x10
    char unk0x12[2];
    float fRange;                           // 0x14
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct Unit
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x10 - 4];
    MissileData* pMissileData;              // 0x10
    char unk0x18[0x28 - 0x18];
    D2SeedStrc pSeed;                       // 0x28
    char unk0x30[8];
    Path* path;                             // 0x38
};

void sub_000000014026B2A0(Path* pPath, Unit* pUnit, int nArg3, int nArg4);   // 0x000000014026B2A0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return static_cast<unsigned int>(lSeed);
}

inline void SEED_Init(D2SeedStrc* pSeed, unsigned int n)
{
    pSeed->nLowSeed = n;
    pSeed->nHighSeed = 0x29A;
}

inline int MISSILE_GetRange(Unit* pUnit)
{
    if (pUnit->dwUnitType == 3 && !pUnit->pMissileData)
        return 0;
    if (pUnit->dwUnitType != 3)
        return 0;
    return pUnit->pMissileData->nRange;
}

inline void MISSILE_SetRange(Unit* pUnit, short nRange)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
        pUnit->pMissileData->nRange = nRange;
}

inline void MISSILE_SetRangeF(Unit* pUnit, float fRange)
{
    if (pUnit->dwUnitType == 3 && pUnit->pMissileData)
        pUnit->pMissileData->fRange = fRange;
}

inline Path* UNITS_GetPath(Unit* pUnit)
{
    D2_ASSERT(pUnit->dwUnitType != 5);
    return pUnit->path;
}

inline void PATH_SetType(Path* pPath, int nType)
{
    pPath->nType = nType;
    pPath->nDirection = 0;
    D2_ASSERT(pPath->nPrevType != 11);
    D2_ASSERT(pPath->nPrevType != 8);
}

inline void PATH_SetDistance(Path* pPath, uint8_t nDistance)
{
    if (nDistance >= 0x4D)
        nDistance = 0x4D;
    pPath->nDistance = nDistance;
    pPath->nMaxDistance = nDistance;
}

// Sends a missile off on a random path, one time in five not at all.
// 0x00000001402DD1C0
void sub_00000001402DD1C0(Unit* pUnit, int nSeed)
{
    if (!pUnit)
        return;
    int nRange = MISSILE_GetRange(pUnit);
    if (nRange >= 0x4E)
    {
        nRange = 0x4D;
        MISSILE_SetRange(pUnit, nRange);
        MISSILE_SetRangeF(pUnit, 3080.0f);
    }
    D2_ASSERT(pUnit->dwUnitType != 5);
    Path* pPath = pUnit->path;
    D2SeedStrc* pSeed = &pUnit->pSeed;
    SEED_Init(pSeed, pPath->nTargetX + nSeed);
    const unsigned int nRoll = SEED_RollRandomNumber(pSeed);
    if (static_cast<int>(nRoll % 100) < 20)
        return;
    pPath->dwFlags &= 0xFFFE00FF;
    pPath->dwFlags |= 0x60000;
    PATH_SetType(pPath, 10);
    PATH_SetDistance(pPath, nRange);
    sub_000000014026B2A0(pPath, pUnit, 0, 1);
}
