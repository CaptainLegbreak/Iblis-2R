struct Item_14146D2F0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30();
};
struct Entry_14146D2F0 { Item_14146D2F0* pItem; void* pUnknown08; };
struct Owner_14146D2F0
{
    char aUnknown00[0x90];
    Entry_14146D2F0* pEntries;     // 0x90
    unsigned long long nCount;     // 0x98
};

// Calls the seventh virtual of every entry's item.
// 0x000000014146D2F0
void sub_000000014146D2F0(Owner_14146D2F0* pOwner)
{
    for (Entry_14146D2F0* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nCount; ++pEntry)
        pEntry->pItem->Slot30();
}
