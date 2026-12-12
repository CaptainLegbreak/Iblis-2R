// Reads one 16-bit entry of an item's data (unit type 4) by index; 0 for anything that is not an item with data.

struct sub_000000014026E080_ItemData
{
    char _unk0x00[0x4E];
    unsigned short aValues[1];                       // +0x4E
};

struct sub_000000014026E080_Unit
{
    int dwUnitType;                                  // +0x00
    unsigned int dwClassId;                          // +0x04
    int id;                                          // +0x08
    int mode;                                        // +0x0C
    sub_000000014026E080_ItemData* pItemData;        // +0x10
};

// 0x000000014026E080
int sub_000000014026E080(sub_000000014026E080_Unit* pItem, int nIndex)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->aValues[nIndex];
    return 0;
}
