#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2DynamicPathStrc
{
    unsigned short unk0x00;
    unsigned short nX;                      // 0x02
    unsigned short unk0x04;
    unsigned short nY;                      // 0x06
    char unk0x08[0x50 - 0x08];
    int nValue50;                           // 0x50
    char unk0x54[0xBD - 0x54];
    unsigned char nValueBD;                 // 0xBD
};

struct D2StaticPathStrc
{
    char unk0x00[0x10];
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x28 - 0x04];
    D2SeedStrc tSeed;                       // 0x28
    char unk0x30[0x08];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;
    };
};

struct EventArgs_140135150
{
    int nX;                                 // 0x00
    int unk0x04;
    int nY;                                 // 0x08
    int unk0x0C;
    int unk0x10;
    int unk0x14;
    int nValue50;                           // 0x18
    int unk0x1C;
    int nValue;                             // 0x20
    int unk0x24;
    int nValueBD;                           // 0x28
    int unk0x2C;
    int unk0x30;
    int unk0x34;
};

void sub_00000001400D1BF0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D1BF0

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nSeed = pSeed->nLowSeed * 1791398085ULL + pSeed->nHighSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(nSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(nSeed >> 32);
    return static_cast<unsigned int>(nSeed);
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

// Sends a unit event with a point one step (nSpread) off the unit's position in a random diagonal direction.
// 0x0000000140135150
void sub_0000000140135150(D2UnitStrc* pUnit, unsigned char nSpread, int nEvent, int nValue)
{
    int nX = UNITS_GetX(pUnit);
    int nY = UNITS_GetY(pUnit);
    int nOffsetX = (SEED_RollRandomNumber(&pUnit->tSeed) % 2) ? -nSpread : nSpread;
    int nOffsetY = (SEED_RollRandomNumber(&pUnit->tSeed) % 2) ? -nSpread : nSpread;
    D2_ASSERT(pUnit->dwUnitType != 5);
    EventArgs_140135150 tArgs = { nX + nOffsetX, 0, nY + nOffsetY, 0, 0, 0, pUnit->pDynamicPath->nValue50, 0, nValue, 0, pUnit->pDynamicPath->nValueBD, 0, 0, 0 };
    sub_00000001400D1BF0(nEvent, pUnit, &tArgs, 0);
}
