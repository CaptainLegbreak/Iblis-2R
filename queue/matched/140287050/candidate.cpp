// argument 8 of sub_0000000140286440 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2PropertyStrc
{
    short nProperty;                        // 0x00
    char _unk0x02[0x10 - 0x02];
};

struct Record_14008A1A0
{
    char _unk0x00[0x30];
    short wUnk30;                           // 0x30
};

struct Record_1401D0020
{
    char _unk0x00[0x0C];
    int nSetItems;                          // 0x0C
    char _unk0x10[0x04];
    D2PropertyStrc aPartialBoni[8];         // 0x14
    D2PropertyStrc aFullBoni[8];            // 0x94
};

extern const int g_0000000141636A30[64];   // 0x0000000141636A30
int ITEMS_GetFileIndex(D2UnitStrc* pItem);   // 0x000000014022CEE0
Record_14008A1A0* sub_000000014008A1A0(unsigned char nVersion, int nId);   // 0x000000014008A1A0
Record_1401D0020* sub_00000001401D0020(unsigned char nVersion, int nId);   // 0x00000001401D0020
unsigned int sub_000000014022EB70(D2UnitStrc* pPlayer, D2UnitStrc* pSetItem, int bCountThisItem);   // 0x000000014022EB70
void sub_0000000140286440(unsigned char nVersion, int nMode, D2UnitStrc* pUnit, D2UnitStrc* pItem, void* pArg5, int nArg6, int nArg7, void* pArg8, const D2PropertyStrc* pProperty, int nState, int nArg11, void* pArg12);   // 0x0000000140286440
// iblis: differs the same object, seen through the types this unit names

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        return pItem->pItemData->dwQualityNo;
    }
    return 2;
}

inline int ITEMMODS_GetSetItemsCountFromMask(unsigned int nMask)
{
    if (nMask >= 64)
    {
        return 0;
    }
    return g_0000000141636A30[nMask];
}

inline bool ITEMMODS_IsPropertySet(const D2PropertyStrc* pProperty)
{
    return pProperty && pProperty->nProperty >= 0;
}

// Gives the wearer the boni of the set an item belongs to: two for each piece worn after the first, and the full
// ones when the set is complete. After Iblis-Codex's ITEMMODS_UpdateFullSetBoni.
// 0x0000000140287050
void ITEMMODS_UpdateFullSetBoni(D2UnitStrc* pUnit, D2UnitStrc* pItem, int nState)
{
    if (!nState)
    {
        return;
    }
    if (ITEMS_GetItemQuality(pItem) != 5)
    {
        return;
    }
    const unsigned char nDataSet = pItem->nDataSet;
    Record_14008A1A0* pSetItem = sub_000000014008A1A0(nDataSet, ITEMS_GetFileIndex(pItem));
    if (!pSetItem)
    {
        return;
    }
    Record_1401D0020* pSet = sub_00000001401D0020(nDataSet, pSetItem->wUnk30);
    if (!pSet)
    {
        return;
    }

    // non-original: the eighth argument below is unused there, and link-time code generation dropped it
    const int nItems = ITEMMODS_GetSetItemsCountFromMask(sub_000000014022EB70(pUnit, pItem, 1));
    const int nCount = nItems < pSet->nSetItems - 1 ? nItems : pSet->nSetItems - 1;
    for (int i = 0; i < 2 * (nCount - 1); ++i)
    {
        const D2PropertyStrc* pProperty = &pSet->aPartialBoni[i];
        if (ITEMMODS_IsPropertySet(pProperty))
        {
            sub_0000000140286440(nDataSet, 4, pUnit, pItem, nullptr, i, 0, nullptr, pProperty, nState, 0, nullptr);
        }
    }

    if (nItems >= pSet->nSetItems)
    {
        for (int i = 0; i < 8; ++i)
        {
            const D2PropertyStrc* pProperty = &pSet->aFullBoni[i];
            if (!ITEMMODS_IsPropertySet(pProperty))
            {
                break;
            }
            sub_0000000140286440(nDataSet, 4, pUnit, pItem, nullptr, i, 0, nullptr, pProperty, nState, 0, nullptr);
        }
    }
}
