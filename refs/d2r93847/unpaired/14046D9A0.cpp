// Advanced-stash stack count getter (D2R-only: item data +0x9C, the save format's trailing 8-bit field).
// Null-check shape as D2MOO's item getters (MIT).
struct D2ItemDataStrc
{
    char _unk0x00[0x9C];
    unsigned char nStackCount;   // +0x9C
};

struct D2UnitStrc
{
    char _unk0x00[0x10];
    D2ItemDataStrc* pItemData;   // +0x10
};

// 0x000000014046D9A0
unsigned char ITEMMODE_GetAdvancedStashStackCount(D2UnitStrc* pItem)
{
    if (!pItem)
    {
        return 0;
    }

    return pItem->pItemData->nStackCount;
}
