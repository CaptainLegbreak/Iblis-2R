#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    char unk0x00[0x28];
    D2SeedStrc tSeed;                       // 0x28
};

struct D2DamageStrc
{
    char unk0x00[0x18];
    int nTickCount;                       // 0x18
    char unk0x1C[4];
    int dwFireDamage;                       // 0x20
    int nBurnDamage;                       // 0x24
    int dwPsnDamage;                          // 0x28
    int dwLtngDamage;                       // 0x2C
    int nMagicDamage;                        // 0x30
    int dwColdDamage;                       // 0x34
    int dwPoisDamage;                       // 0x38
    int dwStunLen;                          // 0x3C
    char unk0x40[0x118 - 0x40];
    int dwColdLen;                          // 0x118
    int dwFrzLen;                           // 0x11C
    int nField0120;                        // 0x120
    int nField0124;                        // 0x124
    int dwStamLeech;                        // 0x128
    int nCalculatedEffect;                      // 0x12C
    char unk0x130[0x144 - 0x130];
    int nEffectParam;                         // 0x144
};

extern const int g_aElements[4];   // 0x00000001416461D8

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    const unsigned int nLow = (unsigned int)lSeed;
    const unsigned int nHigh = (unsigned int)(lSeed >> 32);
    pSeed->nLowSeed = nLow;
    pSeed->nHighSeed = nHigh;
    return nLow;
}

// Adds damage of an element to the damage record; element 10 rolls one of fire, lightning, cold and poison.
// 0x0000000140364990
void sub_0000000140364990(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nElemType, int nDamage, int nLength, int* pResistStatId, int* pElemType)
{
    if (nElemType == 10)
    {
        nElemType = g_aElements[SEED_RollRandomNumber(UNITS_GetSeed(pUnit)) & 3];
        if (nLength <= 0)
            nLength = 50;
        if (pElemType)
            *pElemType = nElemType;
    }

    int nResistStatId = -1;
    switch (nElemType)
    {
    case 1:
        pDamage->dwFireDamage += nDamage;
        pDamage->nEffectParam = 0x20;
        nResistStatId = 39;
        break;
    case 2:
        pDamage->dwLtngDamage += nDamage;
        pDamage->nEffectParam = 0x40;
        nResistStatId = 41;
        break;
    case 3:
        pDamage->nMagicDamage += nDamage;
        nResistStatId = 37;
        break;
    case 4:
        pDamage->dwColdDamage += nDamage;
        pDamage->dwColdLen = nLength;
        pDamage->nEffectParam = 0x30;
        nResistStatId = 43;
        break;
    case 5:
        pDamage->dwPoisDamage += nDamage;
        pDamage->dwStunLen = nLength;
        pDamage->nEffectParam = 0x50;
        nResistStatId = 45;
        break;
    case 6:
        pDamage->nField0120 += nDamage;
        break;
    case 7:
        pDamage->nField0124 += nDamage;
        break;
    case 8:
        pDamage->dwStamLeech += nDamage;
        break;
    case 9:
        pDamage->nCalculatedEffect += nLength;
        pDamage->nCalculatedEffect += nDamage;
        pDamage->nEffectParam = 0x60;
        break;
    case 11:
        pDamage->nBurnDamage += nDamage;
        pDamage->dwPsnDamage = nLength;
        break;
    case 12:
        pDamage->dwColdDamage += nDamage;
        pDamage->dwFrzLen = nLength;
        pDamage->nEffectParam = 0x30;
        nResistStatId = 43;
        break;
    default:
        pDamage->nTickCount += nDamage;
        break;
    }

    if (pResistStatId)
        *pResistStatId = nResistStatId;
}
