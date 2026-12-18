// 0x00000001403CDEB0  Source/D2Common/Items/ItemMods.cpp
// Adapted from Iblis-Codex ITEMMODS_AssignMinDamage (1.14d 0x0065D6E0 area): adds a rolled minimum damage to the
// item's min, two-handed min and throw min damage stats (skipping the one-handed/two-handed stat a weapon does not
// have). D2R takes the data-table set first, asserts the property, and inlines ITEMMODS_AddValueStatEx (with its
// ITEMMODS_SetItemBaseStats) and ITEMMODS_GetItemsTxtRecordFromUnitOrItem.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc;

struct D2PropertyStrc
{
    int nProperty;                                   // +0x00
    int nLayer;                                      // +0x04
    int nMin;                                        // +0x08
    int nMax;                                        // +0x0C
};

struct D2ItemsTxt
{
    char _unk0x000[0x10F];
    unsigned char nMinDam;                           // +0x10F
    unsigned char nMaxDam;                           // +0x110
    unsigned char nMinMisDam;                        // +0x111
    unsigned char nMaxMisDam;                        // +0x112
    unsigned char n2HandMinDam;                      // +0x113
    unsigned char n2HandMaxDam;                      // +0x114
};

int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
const D2ItemsTxt* DATATBLS_GetItemRecordFromItemCode(unsigned char nDataSet, unsigned int nCode, int* pItemId);   // 0x0000000140314070
// iblis: differs this caller passes the set as a byte (movzx ecx, sil)
unsigned int ITEMS_GetBaseCode(D2UnitStrc* pUnit);   // 0x000000014036EF50
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890
int ITEMS_IsThrowable(D2UnitStrc* pUnit);   // 0x0000000140374710
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer);   // 0x00000001402F5DF0
void sub_00000001402F3330(unsigned char nDataSet, D2StatListStrc* pStatList, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F3330
int sub_00000001403D5770(D2UnitStrc* pItem, int nMin, int nMax);   // 0x00000001403D5770
D2StatListStrc* ITEMMODS_GetOrCreateStatList(D2UnitStrc* pOwner, D2UnitStrc* hItem, int nState, unsigned int nFlags);   // 0x00000001403D5230

inline D2ItemsTxt* ITEMMODS_GetItemsTxtRecordFromUnitOrItem(unsigned char nDataSet, D2UnitStrc* pUnit, D2UnitStrc* pItem)
{
    if (pUnit && UNITS_GetUnitType(pUnit) == 4)
    {
#line 869 "D2Common\\src\\Items\\ItemMods.cpp"
        return DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    }
#line 871 "D2Common\\src\\Items\\ItemMods.cpp"
    return DATATBLS_GetItemsTxtRecord(nDataSet, UNITS_GetUnitClassId(pItem, __FILE__, __LINE__));
}

// non-original: only the damage cases of ITEMMODS_SetItemBaseStats are written (the armor case needs callees this
// unit does not otherwise use; the stat is a constant at every call here).
inline void ITEMMODS_SetItemBaseStats(unsigned char nDataSet, D2UnitStrc* pItem, int nStatId)
{
    int nItemId;
    const D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemRecordFromItemCode(nDataSet, ITEMS_GetBaseCode(pItem), &nItemId);
    if (pItemsTxtRecord)
    {
        switch (nStatId)
        {
        case 17:
        case 22:
            if (ITEMS_CheckItemTypeId(pItem, 45))
            {
                if (pItemsTxtRecord->nMaxDam)
                {
                    STATLIST_SetUnitStat(pItem, 22, pItemsTxtRecord->nMaxDam, 0);
                }

                if (pItemsTxtRecord->n2HandMaxDam)
                {
                    STATLIST_SetUnitStat(pItem, 24, pItemsTxtRecord->n2HandMaxDam, 0);
                }

                if (ITEMS_IsThrowable(pItem) && pItemsTxtRecord->nMaxMisDam)
                {
                    STATLIST_SetUnitStat(pItem, 160, pItemsTxtRecord->nMaxMisDam, 0);
                }
            }
            break;

        case 18:
        case 21:
            if (ITEMS_CheckItemTypeId(pItem, 45))
            {
                if (pItemsTxtRecord->nMinDam)
                {
                    STATLIST_SetUnitStat(pItem, 21, pItemsTxtRecord->nMinDam, 0);
                }

                if (pItemsTxtRecord->n2HandMinDam)
                {
                    STATLIST_SetUnitStat(pItem, 23, pItemsTxtRecord->n2HandMinDam, 0);
                }

                if (ITEMS_IsThrowable(pItem) && pItemsTxtRecord->nMinMisDam)
                {
                    STATLIST_SetUnitStat(pItem, 159, pItemsTxtRecord->nMinMisDam, 0);
                }
            }
            break;

        default:
            return;
        }
    }
}

inline int ITEMMODS_AddValueStatEx(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nValue, int nStatId, int nApplyType, int bForceBase, int nState, unsigned int fStatList)
{
    if (bForceBase || nType == 1)
    {
        ITEMMODS_SetItemBaseStats(nDataSet, pItem, nStatId);
    }

    if (!nValue)
    {
        return 0;
    }

    D2StatListStrc* hStatsList = ITEMMODS_GetOrCreateStatList(pUnit, pItem, nState, fStatList);
#line 691 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(hStatsList);
    if (nApplyType)
    {
        nValue = -STATLIST_GetStatValue(nDataSet, hStatsList, nStatId, 0);
    }
    sub_00000001402F3330(nDataSet, hStatsList, nStatId, nValue, 0);
    return 1;
}

// 0x00000001403CDEB0
int sub_00000001403CDEB0(unsigned char nDataSet, int nType, D2UnitStrc* pUnit, D2UnitStrc* pItem, const D2PropertyStrc* pProperty, int nStatId, int nApplyType, int nState, unsigned int fStatList)
{
#line 863 "D2Common\\src\\Items\\ItemMods.cpp"
    D2_ASSERT(pProperty);
    const int nValue = sub_00000001403D5770(pItem, pProperty->nMin, pProperty->nMax);
    D2ItemsTxt* pItemsTxtRecord = ITEMMODS_GetItemsTxtRecordFromUnitOrItem(nDataSet, pUnit, pItem);
    if (!ITEMS_CheckItemTypeId(pItem, 45) || pItemsTxtRecord->nMinDam || !pItemsTxtRecord->n2HandMinDam)
    {
        ITEMMODS_AddValueStatEx(nDataSet, nType, pUnit, pItem, nValue, 21, nApplyType, 0, nState, fStatList);
    }
    if (!ITEMS_CheckItemTypeId(pItem, 45) || pItemsTxtRecord->n2HandMinDam || !pItemsTxtRecord->nMinDam)
    {
        ITEMMODS_AddValueStatEx(nDataSet, nType, pUnit, pItem, nValue, 23, nApplyType, 0, nState, fStatList);
    }
    if (!ITEMS_CheckItemTypeId(pItem, 45) || ITEMS_IsThrowable(pItem))
    {
        ITEMMODS_AddValueStatEx(nDataSet, nType, pUnit, pItem, nValue, 159, nApplyType, 0, nState, fStatList);
    }
    return 1;
}
