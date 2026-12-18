// 0x000000014058A610  Source/D2Game/Items/ItemsMagic.cpp
// Adapted from Iblis-Codex ITEMS_ApplyLowQuality (1.14d, Source/D2Game/ITEMS/ItemsMagic.cpp) and D2MOO (MIT), after
// the verified D2R ITEMS_ApplyLegacyLowQuality (0x14058A960): rolls a LowQualityItems.txt row for the item, cuts its
// durability to 33%, a weapon's damage (and throw damage) or an armour's defence to 75%, keeping the minimums, then
// gives a staff its format's mods.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2SeedStrc;
struct D2ItemDropStrc;
struct D2LowQualityItemsTxt;

struct D2ItemsTxt
{
    char _unk0x00[0x121];
    unsigned char nDurability;                       // +0x121
};

struct D2LowQualityItemsTable
{
    const D2LowQualityItemsTxt* pRows;               // +0x00
    unsigned long long nCount;                       // +0x08
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2LowQualityItemsTable* DATATBLS_GetLowQualityItemsTable(unsigned char nDataSet);   // 0x0000000140314230
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc* pItem);   // 0x000000014036CC80
int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax);   // 0x0000000140153B00
void ITEMS_SetItemRow(D2UnitStrc* pItem, int nRow);   // 0x000000014036DC80
int sub_0000000140373540(D2UnitStrc* pItem);   // 0x0000000140373540
D2SeedStrc* UNITS_GetSeed(D2UnitStrc* pUnit);   // 0x000000014034A1E0
void sub_00000001402F7940(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7940
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F48C0
int ITEMS_IsThrowable(D2UnitStrc* pUnit);   // 0x0000000140374710
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5C60
void ITEMS_AssignStaffModsForFormat(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x000000014058A050

template <typename T>
inline T NarrowCast(unsigned long long nValue)
{
    const T nResult = static_cast<T>(nValue);
#line 22 "Fog\\include\\Fog\\NarrowCast.h"
    D2_ASSERT(static_cast<unsigned long long>(nResult) == nValue && nResult >= 0);
    return nResult;
}

// 0x000000014058A610
int ITEMS_ApplyLowQuality(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pItem);
    const D2LowQualityItemsTable* pLowQualityItemsTable = DATATBLS_GetLowQualityItemsTable(nDataSet);
#line 1626 "D2Game\\src\\Items\\ItemsMagic.cpp"
    const D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pItem, __FILE__, __LINE__));
    if (!pLowQualityItemsTable)
    {
        return 0;
    }

    if (!pItemsTxtRecord)
    {
        return 0;
    }

    const int nCount = NarrowCast<int>(pLowQualityItemsTable->nCount);
    D2SeedStrc* pSeed = ITEMS_GetItemSeed(pItem);
    ITEMS_SetItemRow(pItem, SEED_RollLimitedRandomNumber(pSeed, nCount));

    int nResult = 0;
    if (sub_0000000140373540(pItem))
    {
#line 1639 "D2Game\\src\\Items\\ItemsMagic.cpp"
        if (const D2ItemsTxt* pTxt = DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pItem, __FILE__, __LINE__)))
        {
            int nMaxDurability = 33 * pTxt->nDurability / 100;
            if (nMaxDurability < 1)
            {
                nMaxDurability = 1;
            }

            const unsigned int nHalf = (unsigned int)nMaxDurability / 2;
            unsigned int nDurability = SEED_RollLimitedRandomNumber(UNITS_GetSeed(pItem), nHalf) + nHalf;
            if (!nDurability)
            {
                nDurability = 1;
            }

            sub_00000001402F7940(pItem, 72, nDurability, 0);
            sub_00000001402F7940(pItem, 73, nMaxDurability, 0);
        }
    }

    if (ITEMS_CheckItemTypeId(pItem, 0x2D))
    {
        int nMaxDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 22, 0) / 100;
        if (nMaxDamage < 2)
        {
            nMaxDamage = 2;
        }
        sub_00000001402F7940(pItem, 22, nMaxDamage, 0);

        int nMinDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 21, 0) / 100;
        if (nMinDamage < 1)
        {
            nMinDamage = 1;
        }
        sub_00000001402F7940(pItem, 21, nMinDamage, 0);

        int nMaxSecondaryDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 24, 0) / 100;
        if (nMaxSecondaryDamage < 2)
        {
            nMaxSecondaryDamage = 2;
        }
        sub_00000001402F7940(pItem, 24, nMaxSecondaryDamage, 0);

        int nMinSecondaryDamage = 75 * STATLIST_GetUnitBaseStat(pItem, 23, 0) / 100;
        if (nMinSecondaryDamage < 1)
        {
            nMinSecondaryDamage = 1;
        }
        sub_00000001402F7940(pItem, 23, nMinSecondaryDamage, 0);

        if (ITEMS_IsThrowable(pItem))
        {
            int nMinThrowDamage = 75 * STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 159, 0) / 100;
            if (nMinThrowDamage < 2)
            {
                nMinThrowDamage = 2;
            }
            sub_00000001402F7940(pItem, 159, nMinThrowDamage, 0);

            int nMaxThrowDamage = 75 * STATLIST_UnitGetItemStatOrSkillStatValue(pItem, 160, 0) / 100;
            if (nMaxThrowDamage < 1)
            {
                nMaxThrowDamage = 1;
            }
            sub_00000001402F7940(pItem, 160, nMaxThrowDamage, 0);
        }
        nResult = 1;
    }
    else if (ITEMS_CheckItemTypeId(pItem, 0x32))
    {
        int nArmorClass = 75 * STATLIST_GetUnitBaseStat(pItem, 31, 0) / 100;
        if (nArmorClass <= 0)
        {
            nArmorClass = 1;
        }
        sub_00000001402F7940(pItem, 31, nArmorClass, 0);
        nResult = 1;
    }

    ITEMS_AssignStaffModsForFormat(pItem, pItemDrop);
    return nResult;
}
