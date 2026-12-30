// After Iblis-Codex's ITEMMODS_AssignRuneword (Source/D2Common/ITEMS/ItemMods.cpp).
// The helpers defined inline have no call here: the link inlined them.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2StatListStrc
{
    char _unk0x00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    int dwStateNo;                          // 0x20
    char _unk0x24[0x68 - 0x24];
    D2StatListStrc* pNext;                  // 0x68
    char _unk0x70[0x08];
    D2StatListStrc* pParent;                // 0x78
    char _unk0x80[0x10];
    D2StatListStrc* first;                  // 0x90
    D2StatListStrc* second;                 // 0x98
    D2UnitStrc* pOwner;                     // 0xA0
};
struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x88 - 0x18];
    D2StatListStrc* stats;                  // 0x88
    char _unk0x90[0x1BD - 0x90];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2PropertyStrc
{
    short nProperty;                        // 0x00
    char _unk0x02[0x10 - 0x02];
};
struct D2RunesTxt
{
    char _unk0x00[0x74];
    D2PropertyStrc aProperties[7];          // 0x74
};

D2RunesTxt* sub_000000014022C850(D2UnitStrc* pItem);   // 0x000000014022C850
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void sub_000000014028A490(int nType, D2UnitStrc* pUnit, D2UnitStrc* hItem, const void* pMods, int nIndex, int nMode, const D2PropertyStrc* ptProperty, int nState, int nFlags, void* pContext);   // 0x000000014028A490
void sub_000000014020FDC0(D2UnitStrc* pUnit, D2StatListStrc* pList);   // 0x000000014020FDC0
void STATLIST_MergeStatLists(D2UnitStrc* pTarget, D2UnitStrc* pUnit, int bType);   // 0x000000014020EEF0

inline D2StatListStrc* FindState(D2StatListStrc* pList, int nState)
{
    for (; pList; pList = pList->pNext)
        if (pList->dwStateNo == nState)
            return pList;
    return nullptr;
}
inline D2StatListStrc* GetStatListFromState(D2StatListStrc* pStats, int nState)
{
    D2StatListStrc* pList = FindState(pStats->first, nState);
    if (!pList)
        pList = FindState(pStats->second, nState);
    return pList;
}
inline D2StatListStrc* GetStatListFromFlag(D2StatListStrc* pStats, unsigned int nFlag)
{
    D2StatListStrc* pList;
    for (pList = pStats->first; pList; pList = pList->pNext)
        if (pList->dwFlags & nFlag)
            return pList;
    for (pList = pStats->second; pList; pList = pList->pNext)
        if (pList->dwFlags & nFlag)
            return pList;
    return nullptr;
}
inline D2StatListStrc* STATLIST_GetStatListFromUnitStateOrFlag(D2UnitStrc* pUnit, int nState, unsigned int nFlag)
{
    D2_ASSERT(pUnit);
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return nullptr;
    if (!(pStats->dwFlags & 0x80000000))
        return nullptr;
    if (nState)
        return GetStatListFromState(pStats, nState);
    return GetStatListFromFlag(pStats, nFlag);
}
inline void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int nFlag, int bSet)
{
    if (!pItem || pItem->dwUnitType != 4)
        return;
    D2ItemDataStrc* pItemData = pItem->pItemData;
    if (!pItemData)
        return;
    if (bSet)
        pItemData->dwItemFlags |= nFlag;
    else
        pItemData->dwItemFlags &= ~nFlag;
}
inline D2UnitStrc* STATLIST_GetOwner(D2UnitStrc* pUnit, int* pMode)
{
    if (!pUnit)
    {
        if (pMode) *pMode = 0;
        return nullptr;
    }
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
    {
        if (pMode) *pMode = 0;
        return nullptr;
    }
    if (!pStats->pParent)
    {
        if (pMode) *pMode = 0;
        return nullptr;
    }
    if (!(pStats->pParent->dwFlags & 0x80000000))
    {
        if (pMode) *pMode = 0;
        return nullptr;
    }
    if (pMode)
        *pMode = (pStats->dwFlags & 0x40000000) == 0;
    return pStats->pParent->pOwner;
}
inline void STATLIST_ExpireUnitStatlist(D2UnitStrc* pOwner, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return;
    sub_000000014020D2B0(pUnit->nDataSet, pStats);
}
inline bool ITEMMODS_IsPropertySet(const D2PropertyStrc* pProperty)
{
    return pProperty && pProperty->nProperty >= 0;
}

// Turns an item whose runes spell a runeword into it: flags the item and gives it the word's properties.
// 0x0000000140286DF0
int sub_0000000140286DF0(D2UnitStrc* pItem, D2UnitStrc* pPlayer)
{
    D2RunesTxt* pRunes = sub_000000014022C850(pItem);
    if (!pRunes)
        return 0;
    if (STATLIST_GetStatListFromUnitStateOrFlag(pItem, 0xAB, 0x40))
        return 0;
    ITEMS_SetItemFlag(pItem, 0x4000000, 1);
    int nMode = 0;
    D2UnitStrc* pOwner = STATLIST_GetOwner(pItem, &nMode);
    if (pOwner)
        STATLIST_ExpireUnitStatlist(pOwner, pItem);
    for (int i = 0; i < 7; ++i)
    {
        if (!ITEMMODS_IsPropertySet(&pRunes->aProperties[i]))
            break;
        const D2PropertyStrc* pProperty = &pRunes->aProperties[i];
        sub_000000014028A490(6, pItem, pPlayer, nullptr, i, 0, pProperty, 0xAB, 0x40, nullptr);
    }
    sub_000000014020FDC0(pItem, STATLIST_GetStatListFromUnitStateOrFlag(pItem, 0xAB, 0x40));
    if (pOwner)
        STATLIST_MergeStatLists(pOwner, pItem, nMode);
    return 1;
}
