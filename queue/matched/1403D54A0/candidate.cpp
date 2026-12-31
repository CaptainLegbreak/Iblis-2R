#include "D2Assert.h"

struct D2GameStrc;
struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};
union D2SeedValue
{
    unsigned long long lSeed;
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    char unk0x04[0x24];
    D2SeedStrc tSeed;                       // 0x028
};

int AITACTICS_MoveToTarget(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nMode, int nX, int nY, unsigned char bStep, unsigned short nFlags);   // 0x00000001403D4A30
// iblis: differs the same object, seen through the types this unit names

inline unsigned int SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

inline unsigned int SEED_RollLimited(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_Roll(pSeed) % (unsigned int)nMax;
    return SEED_Roll(pSeed) & (nMax - 1);
}

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

// Sends a unit to a random place on the edge of a square around a point.
// 0x00000001403D54A0
int sub_00000001403D54A0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, unsigned char nRange, int nStep, unsigned short nFlags)
{
    D2_ASSERT(pUnit);
    D2SeedStrc* pSeed = &pUnit->tSeed;
    int nOffsetX, nOffsetY;
    if (SEED_Roll(pSeed) & 1)
    {
        nOffsetX = nRange;
        nOffsetY = SEED_RollLimited(pSeed, nRange);
    }
    else
    {
        nOffsetX = SEED_RollLimited(pSeed, nRange);
        nOffsetY = nRange;
    }
    if (SEED_Roll(pSeed) & 1)
        nOffsetX = -nOffsetX;
    if (SEED_Roll(pSeed) & 1)
        nOffsetY = -nOffsetY;
    return AITACTICS_MoveToTarget(pGame, pUnit, nullptr, nStep == 1 ? 15 : 2, nX + nOffsetX, nY + nOffsetY, 1, nFlags);
}
