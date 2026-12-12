struct D2ItemDataStrc
{
    int dwQualityNo;                // 0x00
};

struct D2UnitStrc
{
    int dwUnitType;                 // 0x00
    int dwClassId;                  // 0x04
    char pad0x08[0x08];
    D2ItemDataStrc* pItemData;      // 0x10
};

// 0x000000014026E060
int sub_000000014026E060(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwQualityNo;
    return 2;
}
