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

void sub_00000001402D2C70(void* pArg1, void* pArg2, D2UnitStrc* pItem, bool bFlag);   // 0x00000001402D2C70

// 0x0000000140378320
bool sub_0000000140378320(void* pArg1, void* pArg2, D2UnitStrc* pItem)
{
    if (ITEMS_CheckItemFlag(pItem, 0x10))
    {
        return false;
    }

    sub_00000001402D2C70(pArg1, pArg2, pItem, true);
    return true;
}
