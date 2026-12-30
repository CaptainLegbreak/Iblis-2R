// After Iblis-Codex's ITEMS_RecalculateSetItemSpecificMods (Source/D2Common/ITEMS/ItemMods.cpp).
// The helpers defined inline have no call here: the link inlined them.
struct D2ItemDataStrc
{
    int dwQualityNo;                        // 0x00
    char unk0x04[0x30];
    int nValue34;                           // 0x34
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char unk0x18[0x1A5];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2StatListStrc
{
    char unk0x00[0x1C];
    int dwFlags;                            // 0x1C
    int dwStateNo;                          // 0x20
};
struct Unit_14020EC20;
struct Entry_14020EC20;
struct Record_14008A1A0
{
    char unk0x00[0x30];
    short wUnk30;                           // 0x30
    short wUnk32;                           // 0x32
    char unk0x34[0x95 - 0x34];
    unsigned char nUnk95;                   // 0x95
};
extern const int g_000000014156F848[6];   // 0x000000014156F848
extern const int g_0000000141636A30[64];   // 0x0000000141636A30

Record_14008A1A0* sub_000000014008A1A0(unsigned char nVersion, int nId);   // 0x000000014008A1A0
Entry_14020EC20* sub_000000014020EC20(Unit_14020EC20* pUnit, int nState);   // 0x000000014020EC20
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pList, int nReset);   // 0x000000014020DFF0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void sub_000000014075F420(const char* szFormat, ...);   // 0x000000014075F420
extern const char g_0000000141568C30[];   // 0x0000000141568C30

inline int ITEMS_GetItemQuality(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwQualityNo;
    return 2;
}
inline int ITEMS_GetFileIndex(D2UnitStrc* pItem)
{
    return pItem->pItemData->nValue34;
}
inline Record_14008A1A0* ITEMS_GetSetItemsTxtRecord(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return nullptr;
    if (ITEMS_GetItemQuality(pItem) != 5)
        return nullptr;
    const int nId = ITEMS_GetFileIndex(pItem);
    return sub_000000014008A1A0(pItem->nItemsTxtVersion, nId);
}
inline int ITEMS_GetSetItemsMask(D2UnitStrc* pItem)
{
    if (!pItem || pItem->dwUnitType != 4)
        return -1;
    if (ITEMS_GetItemQuality(pItem) != 5)
        return -1;
    const int nId = ITEMS_GetFileIndex(pItem);
    Record_14008A1A0* pRecord = sub_000000014008A1A0(pItem->nItemsTxtVersion, nId);
    if (!pRecord)
        return -1;
    return pRecord->wUnk32;
}
inline int ITEMMODS_GetSetItemsCountFromMask(unsigned int nMask)
{
    if (nMask >= 64)
        return 0;
    return g_0000000141636A30[nMask];
}
inline int STATLIST_ToggleSetState(D2UnitStrc* pUnit, int nState, int bActive)
{
    if (!nState)
        return 0;
    D2StatListStrc* pStatList = (D2StatListStrc*)sub_000000014020EC20((Unit_14020EC20*)pUnit, nState);
    if (!pStatList)
        return 0;
    if (bActive)
    {
        if (!(pStatList->dwFlags & 0x2000))
        {
            sub_000000014020D2B0(pUnit->nItemsTxtVersion, pStatList);
            pStatList->dwFlags |= 0x2000;
            Merge(pUnit, pStatList, 1);
            return 1;
        }
    }
    else
    {
        if (pStatList->dwFlags & 0x2000)
        {
            sub_000000014020D2B0(pUnit->nItemsTxtVersion, pStatList);
            pStatList->dwFlags &= ~0x2000;
            Merge(pUnit, pStatList, 1);
            return 1;
        }
    }
    return 0;
}

// Turns a set item's own bonus lists on or off, for the other pieces worn (kind 1) or for their number (kind 2).
// 0x000000014028AB90
int sub_000000014028AB90(D2UnitStrc* pItem, int nSetItemMask)
{
    if (!pItem || pItem->dwUnitType != 4)
        return 0;
    if (ITEMS_GetItemQuality(pItem) != 5)
        return 0;
    Record_14008A1A0* pRecord = ITEMS_GetSetItemsTxtRecord(pItem);
    if (!pRecord)
        return 0;
    switch (pRecord->nUnk95)
    {
    case 0:
        return 0;
    case 1:
    {
        const int nItemIndex = ITEMS_GetSetItemsMask(pItem);
        for (int i = 0; i < 6; ++i)
        {
            int nIndex = i;
            if (nIndex == nItemIndex)
                continue;
            if (nIndex > nItemIndex)
                --nIndex;
            if (nSetItemMask & (1 << i))
                STATLIST_ToggleSetState(pItem, g_000000014156F848[nIndex], 0);
            else
                STATLIST_ToggleSetState(pItem, g_000000014156F848[nIndex], 1);
        }
        break;
    }
    case 2:
    {
        const int nCount = ITEMMODS_GetSetItemsCountFromMask(nSetItemMask) - 1;
        for (int i = 0; i < nCount; ++i)
            STATLIST_ToggleSetState(pItem, g_000000014156F848[i], 0);
        if (nCount < 0)
        {
            sub_000000014075F420("WARNING: Invalid index in ITEMSRecalculateSetItemSpecificMods. See %s:%d", g_0000000141568C30, 0);
            break;
        }
        for (int i = nCount; i < 5; ++i)
            STATLIST_ToggleSetState(pItem, g_000000014156F848[i], 1);
        break;
    }
    }
    return 1;
}
