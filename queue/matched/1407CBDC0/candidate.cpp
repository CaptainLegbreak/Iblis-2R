// True when the first handle's slot carries any of the filter's flag bits (the OR of its items' flags) and the
// second handle's slot carries none of them.
struct Item_00000001407CBDC0
{
    char pad00[0x40];
    unsigned short nFlags;                      // 0x40
};

// One 0x80-byte slot of the handle table.
struct Items_00000001407CBDC0
{
    Item_00000001407CBDC0** ppData;             // 0x00
    unsigned long long nCount;                  // 0x08

    __forceinline Item_00000001407CBDC0** begin() const { return ppData; }
    __forceinline Item_00000001407CBDC0** end() const { return ppData + nCount; }
};

struct Slot_00000001407CBDC0
{
    char pad00[0x50];
    Items_00000001407CBDC0 tItems;              // 0x50
    char pad60[0x20];
};

// The handle table: pages of slot indices and the slot array.
struct Table_00000001407CBDC0
{
    void* p00;                                  // 0x00
    unsigned int** ppPages;                     // 0x08
    char pad10[0x28];
    Slot_00000001407CBDC0* pSlots;              // 0x38
};

struct Filter_00000001407CBDC0
{
    Table_00000001407CBDC0* pTable;             // 0x00
    unsigned short nMask;                       // 0x08
};

// 0x00000001407CBDC0
bool sub_00000001407CBDC0(Filter_00000001407CBDC0* pThis, unsigned int nHandle, unsigned int nOther)
{
    Table_00000001407CBDC0* pTable = pThis->pTable;
    const Slot_00000001407CBDC0* pOther = &pTable->pSlots[pTable->ppPages[(nOther >> 8) & 0xFFF][nOther & 0xFF]];
    unsigned short nOtherFlags = 0;
    unsigned short nFlags = nOtherFlags;
    const Slot_00000001407CBDC0* pSlot = &pTable->pSlots[pTable->ppPages[(nHandle >> 8) & 0xFFF][nHandle & 0xFF]];
    for (Item_00000001407CBDC0* pItem : pSlot->tItems)
        nFlags |= pItem->nFlags;
    if (!(nFlags & pThis->nMask))
        return false;
    for (Item_00000001407CBDC0* pItem : pOther->tItems)
        nOtherFlags |= pItem->nFlags;
    if (nOtherFlags & pThis->nMask)
        return false;
    return true;
}
