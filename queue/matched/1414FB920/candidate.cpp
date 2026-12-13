struct Item_1414FB920
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30();
};
struct Entry_1414FB920 { Item_1414FB920* pItem; void* pUnknown08; };
struct Owner_1414FB920
{
    char aUnknown00[0x90];
    Entry_1414FB920* pEntries;     // 0x90
    unsigned long long nCount;     // 0x98
};

// Calls the seventh virtual of every entry's item.
// 0x00000001414FB920
void sub_00000001414FB920(Owner_1414FB920* pOwner)
{
    for (Entry_1414FB920* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nCount; ++pEntry)
        pEntry->pItem->Slot30();
}
