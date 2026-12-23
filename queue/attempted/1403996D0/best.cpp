#include "D2Assert.h"

struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x01C
    char unk0x20[0xB10];
    unsigned int aStateBits[8];             // 0xB30
};
union D2SeedStrc
{
    struct
    {
        unsigned int nLowSeed;
        unsigned int nHighSeed;
    };
    unsigned long long lSeed;
};
inline unsigned long long SEED_Roll(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ull * pSeed->nLowSeed;
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    return lSeed;
}
struct D2UnitStrc;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x0
    int dwClassId;                          // 0x4
    int id;                                 // 0x8
    int mode;                               // 0xC
    char unk0x10[0x18];
    D2SeedStrc tSeed;                       // 0x28
    char unk0x30[0x58];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0[0x2D0];
    int nFlagCount;                         // 0x2D0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit)
    {
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
        case 3:
            if (nState >= 0 && nState < DATATBLS_GetDataTables(pUnit->nItemsTxtVersion)->nFlagCount)
            {
                D2StatListExStrc* stats = pUnit->stats;
                if (stats && stats->dwFlags < 0)
                    return (stats->aStateBits[nState / 32] & (1u << (nState % 32))) != 0;
            }
            break;
        }
    }
    return 0;
}

struct D2DamageStrc
{
    char unk0x000[0x38];
    int dwPoisDamage;                       // 0x038
    char unk0x03C[0xF8];
    int dwDmgTotal;                         // 0x134
};
struct Linked_14006CB50
{
    char unk0x00[0xF0];
    unsigned char nModeFlags;               // 0xF0
};
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50
struct Unit;
int sub_0000000140256210(Unit* unit);   // 0x0000000140256210

inline D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return &pUnit->tSeed;
}
inline int MONSTERUNIQUE_TestMonModeFlag(unsigned char nVersion, int nClassId, int nMode)
{
    const Linked_14006CB50* pRecord = sub_000000014006CB50(nVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nModeFlags & (1 << nMode);
}

// Whether a hit is too weak to make the unit flinch (or it is frozen, or a monster that never does).
// 0x00000001403996D0
int SUNITDMG_ShouldSkipHitRecovery(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nHitClass)
{
    if (STATES_CheckState(pUnit, 1))
        return 1;
    if (pDamage->dwPoisDamage && pDamage->dwPoisDamage == pDamage->dwDmgTotal)
        return 1;
    if (pDamage->dwDmgTotal < 0x100)
        return 1;
    const int nDamage = pDamage->dwDmgTotal;
    const int nMaxLife = sub_0000000140256210(reinterpret_cast<Unit*>(pUnit));
    int nDivisor;
    switch (nHitClass)
    {
    case 2:
    case 6:
    case 10:
    case 11:
        nDivisor = 8;
        break;
    case 4:
    case 8:
        nDivisor = 32;
        break;
    case 5:
        nDivisor = 64;
        break;
    case 1:
    case 3:
    case 7:
    case 9:
    case 12:
    default:
        nDivisor = 16;
        break;
    }
    if (nDamage < nMaxLife / nDivisor)
        return 1;
    if (nDamage < nMaxLife / (nDivisor / 2) && !(SEED_Roll(UNITS_GetSeed(pUnit)) & 1))
        return 1;
    if (nDamage < nMaxLife / (nDivisor / 4) && !(SEED_Roll(UNITS_GetSeed(pUnit)) & 3))
        return 1;
    if (pUnit && pUnit->dwUnitType == 1 && !MONSTERUNIQUE_TestMonModeFlag(pUnit->nItemsTxtVersion, pUnit->dwClassId, 3))
        return 1;
    return 0;
}
