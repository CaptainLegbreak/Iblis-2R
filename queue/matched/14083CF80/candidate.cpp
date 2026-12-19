// True when the first handle's slot carries any of the filter's flag bits (the OR of its items' flags) and the
// second handle's slot carries none of them.
struct Item_000000014083CF80
{
    char pad00[0x40];
    unsigned short nFlags;                      // 0x40
};

// One 0x80-byte slot of the handle table.
struct Items_000000014083CF80
{
    Item_000000014083CF80** ppData;             // 0x00
    unsigned long long nCount;                  // 0x08

    __forceinline Item_000000014083CF80** begin() const { return ppData; }
    __forceinline Item_000000014083CF80** end() const { return ppData + nCount; }
};

struct Slot_000000014083CF80
{
    char pad00[0x50];
    Items_000000014083CF80 tItems;              // 0x50
    char pad60[0x20];
};

// The handle table: pages of slot indices and the slot array.
struct Table_000000014083CF80
{
    void* p00;                                  // 0x00
    unsigned int** ppPages;                     // 0x08
    char pad10[0x28];
    Slot_000000014083CF80* pSlots;              // 0x38
};

struct Filter_000000014083CF80
{
    Table_000000014083CF80* pTable;             // 0x00
    unsigned short nMask;                       // 0x08
};

// 0x000000014083CF80
bool sub_000000014083CF80(Filter_000000014083CF80* pThis, unsigned int nHandle, unsigned int nOther)
{
    Table_000000014083CF80* pTable = pThis->pTable;
    const Slot_000000014083CF80* pOther = &pTable->pSlots[pTable->ppPages[(nOther >> 8) & 0xFFF][nOther & 0xFF]];
    unsigned short nOtherFlags = 0;
    unsigned short nFlags = nOtherFlags;
    const Slot_000000014083CF80* pSlot = &pTable->pSlots[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    for (Item_000000014083CF80* pItem : pSlot->tItems)
        nFlags |= pItem->nFlags;
    if (!(nFlags & pThis->nMask))
        return false;
    for (Item_000000014083CF80* pItem : pOther->tItems)
        nOtherFlags |= pItem->nFlags;
    if (nOtherFlags & pThis->nMask)
        return false;
    return true;
}
