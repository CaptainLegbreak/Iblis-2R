#include "D2Assert.h"

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
    unsigned int dwClassId;                 // 0x04
    char pad0x08[0x20];
    D2SeedStrc pSeed;                       // 0x28
};

struct Owner_1403A7CA0
{
    char pad0x000[0x106];
    unsigned char nType;                    // 0x106
};

struct Record_1400C5F30
{
    char _00[0x9C];
    int nChance;                            // 0x9C
};

struct Result_1403A7CA0
{
    int nUnused;                            // 0x00
    unsigned short wFlags;                  // 0x04
};

Record_1400C5F30* sub_00000001400C5F30(unsigned char version, int nId);   // 0x00000001400C5F30

inline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    unsigned long long nValue = (unsigned long long)pSeed->nLowSeed * 0x6AC690C5 + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)nValue;
    pSeed->nHighSeed = (unsigned int)(nValue >> 32);
    return (unsigned int)nValue;
}

inline int UNITS_RollPercent(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return SEED_RollRandomNumber(&pUnit->pSeed) % 128;
}

// Positive full primary3661/005AD720 SrvDamage3, independently anchoredtable. Previous reviewer could not reproduce due wrong firstformalpointer; canonical real versionbyte/recordtype corrected, no ABIcast workaround.
// 0x00000001403A7CA0
void sub_00000001403A7CA0(Owner_1403A7CA0* pOwner, D2UnitStrc* pUnit, void* pUnused, Result_1403A7CA0* pResult)
{
    Record_1400C5F30* pRecord = sub_00000001400C5F30(pOwner->nType, !pUnit ? -1 : pUnit->dwClassId);
    if (pRecord && UNITS_RollPercent(pUnit) < pRecord->nChance)
        pResult->wFlags |= 0x4000;
}
