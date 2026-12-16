struct D2ItemDataStrc
{
    char _pad00[0x18];
    unsigned int dwItemFlags;   // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;             // 0x00
    char _pad04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;  // 0x10
};

inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        return pItem->pItemData->dwItemFlags & dwFlag;
    }
    return 0;
}

void sub_000000014031C6E0(void* pArg1, void* pArg2, D2UnitStrc* pItem, bool bFlag);   // 0x000000014031C6E0

// 0x00000001403C3FF0
bool sub_00000001403C3FF0(void* pArg1, void* pArg2, D2UnitStrc* pItem)
{
    if (ITEMS_CheckItemFlag(pItem, 0x10))
    {
        return false;
    }

    sub_000000014031C6E0(pArg1, pArg2, pItem, true);
    return true;
}
