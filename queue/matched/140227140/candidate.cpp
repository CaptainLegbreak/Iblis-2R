// Reads one 16-bit entry of an item's data (unit type 4) by index; 0 for anything that is not an item with data.

struct sub_0000000140227140_ItemData
{
    char _unk0x00[0x4E];
    unsigned short aValues[1];                       // +0x4E
};

struct sub_0000000140227140_Unit
{
    int dwUnitType;                                  // +0x00
    unsigned int dwClassId;                          // +0x04
    int id;                                          // +0x08
    int mode;                                        // +0x0C
    sub_0000000140227140_ItemData* pItemData;        // +0x10
};

// 0x0000000140227140
int sub_0000000140227140(sub_0000000140227140_Unit* pItem, int nIndex)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->aValues[nIndex];
    return 0;
}
