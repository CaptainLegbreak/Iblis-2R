// 0x000000014146D280  lane 2r-djd1
// True when every entry's object answers true from its fourth virtual (the end is re-read on each step).
struct Item_14146D280
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual bool IsReady();                     // slot 0x18
};

struct Entry_14146D280
{
    Item_14146D280* pItem;                      // 0x00
    void* p08;                                  // 0x08
};

struct Owner_14146D280
{
    char pad00[0x90];
    Entry_14146D280* pEntries;                  // 0x90
    unsigned long long nEntries;                // 0x98
};

// 0x000000014146D280
bool sub_000000014146D280(Owner_14146D280* pOwner)
{
    for (Entry_14146D280* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
    {
        if (!pEntry->pItem->IsReady())
            return false;
    }
    return true;
}
