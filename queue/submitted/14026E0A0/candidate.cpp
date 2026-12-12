struct D2ItemDataStrc
{
    char pad0x00[0x18];
    unsigned int dwItemFlags;       // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                 // 0x00
    int dwClassId;                  // 0x04
    char pad0x08[0x08];
    D2ItemDataStrc* pItemData;      // 0x10
};

// 0x000000014026E0A0
unsigned int sub_000000014026E0A0(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}
