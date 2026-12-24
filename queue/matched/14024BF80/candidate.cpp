#include "D2Assert.h"

struct D2InventoryStrc;
struct D2StatListStrc;
struct StatRecord_1400DD5D0;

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

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
StatRecord_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nStatId);   // 0x00000001400DD5D0
// iblis: differs the same object, seen through the types this unit names
int sub_000000014020BB70(D2StatListStrc* pStatList, int nLayerStat, StatRecord_1400DD5D0* pRecord);   // 0x000000014020BB70
// iblis: differs the same object, seen through the types this unit names
D2InventoryStrc* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
// iblis: differs the same object, seen through the types this unit names
D2UnitStrc* Weapon(D2UnitStrc* pUnit);   // 0x000000014023B720
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140241B30(D2UnitStrc* pUnit, D2InventoryStrc* pInventory, unsigned char bUnused);   // 0x0000000140241B30
// iblis: differs the same object, seen through the types this unit names
int sub_000000014024BDA0(int nLevel, int* pValues);   // 0x000000014024BDA0
int sub_000000014024BE40(void* pUnused, D2UnitStrc* pUnit, void* pUnused2, int bQuarter);   // 0x000000014024BE40
// iblis: differs the same object, seen through the types this unit names
int sub_000000014028D240(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x000000014028D240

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

    StatRecord_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->nDataSet, nStatId);
    if (!pRecord)
    {
        return 0;
    }

    return sub_000000014020BB70(pStatList, (nStatId << 16) | nLayer, pRecord);
}

inline int SKILLS_GetWeaponDamage(D2UnitStrc* pUnit)
{
    D2UnitStrc* pItem = Weapon(pUnit);
    if (pItem && sub_0000000140241B30(pUnit, sub_0000000140236970(pUnit), 0) == 2)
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
// 0x000000014024BF80
int SKILLS_GetMinPhysDamage(unsigned char nDataSet, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int bAddWeaponDamage)
{
    Record_1401B7560* pSkillsTxtRecord = sub_0000000140067390(nDataSet, nSkillId);
    if (!pSkillsTxtRecord)
    {
        return 1;
    }

    if (pSkillsTxtRecord->nFlags[1] & 2)
    {
        // the version and the skill id go here; nothing reads them and the link dropped both
        return sub_000000014024BE40(nullptr, pUnit, nullptr, 1);
    }

    int nDamage = 0;
    if (pSkillsTxtRecord->nSrcDam && bAddWeaponDamage)
    {
        int nWeaponDamage;
        nWeaponDamage = SKILLS_GetWeaponDamage(pUnit);
        nDamage = nWeaponDamage * pSkillsTxtRecord->nSrcDam / 128;
    }

    nDamage += pSkillsTxtRecord->dwMinDam + sub_000000014024BDA0(nSkillLevel, pSkillsTxtRecord->dwMinLvlDam);
    if (pSkillsTxtRecord->dwDmgSymPerCalc != -1)
    {
        const int nPercentage = sub_000000014028D240(nDataSet, pUnit, pSkillsTxtRecord->dwDmgSymPerCalc, nSkillId, nSkillLevel);
        if (nPercentage)
        {
            nDamage += DATATBLS_ApplyRatio(nDamage, nPercentage, 100);
        }
    }

    return nDamage << pSkillsTxtRecord->nToHitShift;
}
