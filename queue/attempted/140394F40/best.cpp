// SUNITDMG_ApplyDamageBonuses: the unit's weapon damage (or its own when it has no weapon) plus its flat and percent
// damage bonuses, rolled between minimum and maximum and scaled by the source's share of 128.
// After Iblis-Codex's SUNITDMG_ApplyDamageBonuses (Source/D2Game/UNIT/SUnitDmg.cpp).
#include "D2Assert.h"

struct StatList;
struct StatRecord;
struct Inventory;
struct D2SkillStrc;
struct SeedOwner_0000000140392DD0;

struct D2UnitStrc
{
    int dwUnitType;                 // 0x00
    unsigned int dwClassId;         // 0x04
    char pad08[0x80];
    StatList* stats;                // 0x88
    char pad90[0x12D];
    unsigned char tableIndex;       // 0x1BD
};

struct Record_14025BCE0
{
    char pad00[0x116];
    short nStrBonus;                // 0x116
    short nDexBonus;                // 0x118
};

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
D2UnitStrc* sub_00000001402826C0(D2UnitStrc* pUnit);   // 0x00000001402826C0
int sub_0000000140288A60(D2UnitStrc* pUnit, Inventory* pInventory, unsigned char nMode);   // 0x0000000140288A60
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x00000001402945D0
int sub_0000000140392DD0(SeedOwner_0000000140392DD0* pOwner, int nMin, int nMax, int nMinPercent, int nMaxPercent, int nBonus);   // 0x0000000140392DD0

// 0x0000000140254590 (inlined)
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    StatList* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStatList, (nStat << 16) + nLayer, pRecord);
}

inline short ITEMS_GetStrengthBonus(D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = 0;

    if (pItem && pItem->dwUnitType == 4)
    {
        pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        if (pRecord && pRecord->nStrBonus != 1)
        {
            return pRecord->nStrBonus;
        }
    }

    return 100;
}

inline short ITEMS_GetDexBonus(D2UnitStrc* pItem)
{
    short nBonus = 100;
    if (pItem && pItem->dwUnitType == 4)
    {
        Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->tableIndex, pItem->dwClassId);
        if (pRecord && pRecord->nDexBonus != 1)
            nBonus = pRecord->nDexBonus;
    }
    return nBonus;
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nMultiplier * (nValue / nDivisor);
    }
    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
            return (int)((long long)nValue * nMultiplier / nDivisor);
        return nValue * (nMultiplier / nDivisor);
    }
    return nValue * nMultiplier / nDivisor;
}

// 0x0000000140394F40
int SUNITDMG_ApplyDamageBonuses(D2UnitStrc* pUnit, int bGetStats, D2UnitStrc* pItem, int nMinDmg, int nMaxDmg,
                                int nDamagePercent, int nDamage, unsigned char nSrcDam)
{
    if (bGetStats)
    {
        if (!pItem)
            pItem = sub_00000001402826C0(pUnit);

        if (pItem)
        {
            if (sub_0000000140288A60(pUnit, (Inventory*)sub_000000014027D6D0(pUnit), 0) == 2)
            {
                nMinDmg = STATLIST_UnitGetStatValue(pUnit, 23, 0);
                nMaxDmg = STATLIST_UnitGetStatValue(pUnit, 24, 0);
            }
            else
            {
                nMinDmg = STATLIST_UnitGetStatValue(pUnit, 21, 0);
                nMaxDmg = STATLIST_UnitGetStatValue(pUnit, 22, 0);
            }
        }
        else
        {
            nMinDmg = STATLIST_UnitGetStatValue(pUnit, 21, 0);
            if (nMinDmg <= 0)
                nMinDmg = 1;

            nMaxDmg = STATLIST_UnitGetStatValue(pUnit, 22, 0);
            if (nMaxDmg <= 1)
                nMaxDmg = 2;
        }

        nMinDmg <<= 8;
        nMaxDmg <<= 8;
    }

    D2_ASSERT(pUnit);

    const int nBonus = STATLIST_UnitGetStatValue(pUnit, 111, 0) << 8;
    nMinDmg += (STATLIST_UnitGetStatValue(pUnit, 185, 0) << 8) + nBonus;
    nMaxDmg += (STATLIST_UnitGetStatValue(pUnit, 186, 0) << 8) + nBonus;

    if (nMinDmg < 1)
        nMinDmg = 256;

    if (nMaxDmg <= nMinDmg)
        nMaxDmg = nMinDmg + 256;

    nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 25, 0);
    const int nMinPercent = STATLIST_UnitGetStatValue(pUnit, 18, 0);
    const int nMaxPercent = STATLIST_UnitGetStatValue(pUnit, 17, 0);

    if (pItem)
    {
        int nFactor = ITEMS_GetStrengthBonus(pItem);
        if (nFactor)
            nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 0, 0) * nFactor / 100;

        nFactor = ITEMS_GetDexBonus(pItem);
        if (nFactor)
            nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 2, 0) * nFactor / 100;

        nDamagePercent += SKILLS_GetWeaponMasteryBonus(pUnit, pItem, nullptr, 1);
    }
    else if (bGetStats)
    {
        nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 0, 0);
    }

    if (nDamagePercent <= -90)
        nDamagePercent = -90;

    int nResult = sub_0000000140392DD0((SeedOwner_0000000140392DD0*)pUnit, nMinDmg, nMaxDmg,
                                       nMinPercent + nDamagePercent, nMaxPercent + nDamagePercent, nDamage);
    if (nSrcDam != 0x80)
        nResult = DATATBLS_ApplyRatio(nResult, nSrcDam, 0x80);

    return nResult;
}
