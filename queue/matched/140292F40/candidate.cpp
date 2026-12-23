#include "D2Assert.h"

struct D2InventoryStrc;
struct D2StatListStrc;
struct StatRecord_1400F94C0;

struct D2UnitStrc
{
    char _unk0x00[0x88];
    D2StatListStrc* stats;            // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};

struct Record_1401B7560
{
    char _unk0x00[0x24];
    unsigned char nFlags[4];                // 0x24
    char _unk0x28[0x24C - 0x28];
    unsigned char nToHitShift;              // 0x24C
    unsigned char nSrcDam;                  // 0x24D
    char _unk0x24E[0x250 - 0x24E];
    int dwMinDam;                           // 0x250
    int dwMaxDam;                           // 0x254
    int dwMinLvlDam[5];                     // 0x258
    int dwMaxLvlDam[5];                     // 0x26C
    int dwDmgSymPerCalc;                    // 0x280
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
StatRecord_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nStatId);   // 0x00000001400F94C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140250F10(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400F94C0* pRecord);   // 0x0000000140250F10
// iblis: differs the same object, seen through the types this unit names
D2InventoryStrc* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* Weapon(D2UnitStrc* pUnit);   // 0x00000001402826C0
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140288A60(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, unsigned char bUnused);   // 0x0000000140288A60
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140292D60(int nLevel, int* pValues);   // 0x0000000140292D60
int sub_0000000140292E00(void* pUnused, D2UnitStrc* pUnit, void* pUnused2, int bQuarter);   // 0x0000000140292E00
// iblis: differs the same object, seen through the types this unit names
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001402C1610

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer)
{
    if (!pUnit)
    {
        return 0;
    }

    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
    {
        return 0;
    }

    StatRecord_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_0000000140250F10(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int SKILLS_GetWeaponDamage(D2UnitStrc* pUnit)
{
    D2UnitStrc* pItem = Weapon(pUnit);
    if (pItem && sub_0000000140288A60(pUnit, sub_000000014027D6D0(pUnit), 0) == 2)
    {
        return STATLIST_UnitGetStatValue(pItem, 23, 0);
    }
    return STATLIST_UnitGetStatValue(pUnit, 21, 0);
}

inline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
    {
        return 0;
    }

    if (nValue > 0x100000)
    {
        if (nDivisor > (nValue >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nMultiplier * (nValue / nDivisor);
    }

    if (nMultiplier > 0x10000)
    {
        if (nDivisor > (nMultiplier >> 4))
        {
            return static_cast<int>(static_cast<long long>(nValue) * nMultiplier / nDivisor);
        }
        return nValue * (nMultiplier / nDivisor);
    }

    return nValue * nMultiplier / nDivisor;
}

// Returns the smallest physical damage of a skill at a level, with the weapon's share when asked, shifted to its precision.
// After Iblis-Codex's SKILLS_GetMinPhysDamage.
// 0x0000000140292F40
int SKILLS_GetMinPhysDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bAddWeaponDamage)
{
    Record_1401B7560* pSkillsTxtRecord = sub_000000014006CD90(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    if (pSkillsTxtRecord->nFlags[1] & 2)
    {
        // the version and the skill id go here; nothing reads them and the link dropped both
        return sub_0000000140292E00(nullptr, pUnit, nullptr, 1);
    }

    int nDamage = 0;
    if (pSkillsTxtRecord->nSrcDam && bAddWeaponDamage)
    {
        int nWeaponDamage;
        nWeaponDamage = SKILLS_GetWeaponDamage(pUnit);
        nDamage = nWeaponDamage * pSkillsTxtRecord->nSrcDam / 128;
    }

    nDamage += pSkillsTxtRecord->dwMinDam + sub_0000000140292D60(nSkillLevel, pSkillsTxtRecord->dwMinLvlDam);
    if (pSkillsTxtRecord->dwDmgSymPerCalc != -1)
    {
        const int nPercentage = sub_00000001402C1610(nDataSet, pUnit, pSkillsTxtRecord->dwDmgSymPerCalc, nSkillId, nSkillLevel);
        if (nPercentage)
        {
            nDamage += DATATBLS_ApplyRatio(nDamage, nPercentage, 100);
        }
    }

    return nDamage << pSkillsTxtRecord->nToHitShift;
}
