// iblis: std:c++17
// SKILLDESC_ThrowDamageCallback
// The damage of the thrown weapon for a skill's description: a throwing potion's missile damage, or the item's own throwing
// damage with the unit's bonuses. Follows the Debug build's 0x140853940.
#include "D2Assert.h"

struct D2SkillStrc;
struct StatRecord;
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    char unk0x20[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x80];
    D2StatListStrc* stats;            // 0x88
    char unk0x90[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct StatList;
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
struct Record_140214DE0
{
    char unk0x00[0x102];
    short nMissileType;                     // 0x102
    char unk0x104[0x116 - 0x104];
    short nStrBonus;                        // 0x116
    short nDexBonus;                        // 0x118
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
int sub_0000000140228C10(D2UnitStrc* pItem);   // 0x0000000140228C10
struct UNIT;
struct Unit;
struct Inventory;
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
int SKILLS_GetWeaponMasteryBonus(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType);   // 0x000000014024D610
int ITEMSIsA(UNIT* hItem, int nArg2);   // 0x000000014022CD00
struct Record_1400C5F30
{
    char unk0x00[0x10C];
    unsigned char nElemType;                // 0x10C
    char unk0x10D[0x144 - 0x10D];
    int nElemLen;                           // 0x144
};
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
int MISSILE_GetMinDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x0000000140293840
int MISSILE_GetMinElemDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x0000000140293B60
int MISSILE_GetMaxDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x00000001402939D0
int MISSILE_GetMaxElemDamage(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel);   // 0x0000000140293CF0
int SKILLDESC_GetElementalDamage(D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg5, D2SkillStrc* pSkill);   // 0x00000001401C2990

inline int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStatList = pUnit->stats;
    if (!pStatList)
        return 0;
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(reinterpret_cast<StatList*>(pStatList), nStat << 16 | nLayer, pRecord);
}

inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATLIST_CheckState(D2StatListStrc* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (pStatList->dwFlags >= 0)
        return 0;
    return pStatList->aStates[nState >> 5] & (1 << (nState & 31));
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        if (nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
            return 0;
        return STATLIST_CheckState(pUnit->stats, nState);
    }
    return 0;
}

inline Record_140214DE0* ITEMS_GetItemsTxtRecord(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    return sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
}

inline short ITEMS_GetStrengthBonus(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 100;
    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    if (!pItemsTxtRecord)
        return 100;
    if (pItemsTxtRecord->nStrBonus == 1)
        return 100;
    return pItemsTxtRecord->nStrBonus;
}

inline short ITEMS_GetDexBonus(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 100;
    Record_140214DE0* pItemsTxtRecord = sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId);
    if (!pItemsTxtRecord)
        return 100;
    if (pItemsTxtRecord->nDexBonus == 1)
        return 100;
    return pItemsTxtRecord->nDexBonus;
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

inline int ITEMS_GetMissileType(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
        return static_cast<unsigned short>(sub_0000000140214DE0(pItem->nVersion, pItem->dwClassId)->nMissileType);
    return -1;
}

inline unsigned char MISSILE_GetElemTypeFromMissileId(unsigned char nVersion, int nMissileId)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(nVersion, nMissileId);
    if (pMissilesTxtRecord)
        return pMissilesTxtRecord->nElemType;
    return 0;
}

inline int MISSILE_GetElementalLength(unsigned char nVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissileId, int nLevel)
{
    Record_1400C5F30* pMissilesTxtRecord = sub_00000001400C5F30(nVersion, nMissileId);
    if (!pMissilesTxtRecord)
        return 0;
    return pMissilesTxtRecord->nElemLen;
}

#define D2MAX(a, b) ((a) > (b) ? (a) : (b))

// 0x00000001401C54D0
void SKILLDESC_ThrowDamageCallback(unsigned char nVersion, D2UnitStrc* pUnit, int* pMinDamage, int* pMaxDamage, int* pColor, int nArg6, int nArg7, D2SkillStrc* pSkill, int nRatio, D2UnitStrc* pItem)
{
    *pMinDamage = 0;
    *pMaxDamage = 0;
    if (!pSkill)
        return;
    if (!pItem)
    {
        void* pInventory = sub_0000000140236970(reinterpret_cast<Unit*>(pUnit));
        if (!pInventory)
            return;
        pItem = reinterpret_cast<D2UnitStrc*>(sub_000000014023FBB0(reinterpret_cast<Inventory*>(pInventory)));
    }
    if (!pItem || !sub_0000000140228C10(pItem))
        return;

    if (ITEMSIsA(reinterpret_cast<UNIT*>(pItem), 38))
    {
        const int nMissileId = ITEMS_GetMissileType(pItem);
        *pColor = 0;
        int nMin = MISSILE_GetMinDamage(nVersion, nullptr, pUnit, nMissileId, 1) + MISSILE_GetMinElemDamage(nVersion, nullptr, pUnit, nMissileId, 1);
        int nMax = MISSILE_GetMaxDamage(nVersion, nullptr, pUnit, nMissileId, 1) + MISSILE_GetMaxElemDamage(nVersion, nullptr, pUnit, nMissileId, 1);
        switch (MISSILE_GetElemTypeFromMissileId(nVersion, nMissileId))
        {
        case 5:
        {
            *pColor = 2;
            int nLength = MISSILE_GetElementalLength(nVersion, nullptr, pUnit, nMissileId, 1) / 25;
            if (nLength <= 0)
                nLength = 1;
            nMin /= nLength;
            nMax /= nLength;
            break;
        }
        case 4:
            *pColor = 3;
            break;
        case 1:
            *pColor = 1;
            break;
        case 2:
            *pColor = 4;
            break;
        }
        nMin >>= 8;
        nMax >>= 8;
        nMax = D2MAX(nMax, nMin);
        *pMinDamage = nMin;
        *pMaxDamage = nMax;
    }
    else
    {
        int nDamagePercent = 0;
        int nBonus = ITEMS_GetStrengthBonus(pItem);
        if (nBonus != 0)
            nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 0, 0) * nBonus / 100;
        nBonus = ITEMS_GetDexBonus(pItem);
        if (nBonus != 0)
            nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 2, 0) * nBonus / 100;
        *pMinDamage = STATLIST_UnitGetStatValue(pUnit, 159, 0);
        *pMaxDamage = STATLIST_UnitGetStatValue(pUnit, 160, 0);
        nDamagePercent += STATLIST_UnitGetStatValue(pUnit, 25, 0);
        int nMinPercent = STATLIST_UnitGetStatValue(pUnit, 18, 0);
        int nMaxPercent = STATLIST_UnitGetStatValue(pUnit, 17, 0);
        nDamagePercent += nArg6;
        if (STATES_CheckState(pUnit, 78))
            nDamagePercent += SKILLS_GetWeaponMasteryBonus(pUnit, pItem, pSkill, 1);
        nDamagePercent = D2MAX(nDamagePercent, -90);
        *pMinDamage += DATATBLS_ApplyRatio(*pMinDamage, nDamagePercent + nMinPercent, 100);
        *pMaxDamage += DATATBLS_ApplyRatio(*pMaxDamage, nDamagePercent + nMaxPercent, 100);
        if (*pMaxDamage < *pMinDamage)
            *pMaxDamage = *pMinDamage;
        int nElemMin = 0;
        int nElemMax = 0;
        SKILLDESC_GetElementalDamage(pUnit, &nElemMin, &nElemMax, pColor, 0, pSkill);
        if (nElemMax < nElemMin)
            nElemMax = nElemMin;
        *pMinDamage += nElemMin;
        *pMaxDamage += nElemMax;
    }
}
