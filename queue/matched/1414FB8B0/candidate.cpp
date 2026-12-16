// 0x00000001414FB8B0  lane 2r-djd1
// True when every entry's object answers true from its fourth virtual (the end is re-read on each step).
struct Item_1414FB8B0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual bool IsReady();                     // slot 0x18
};

struct Entry_1414FB8B0
{
    Item_1414FB8B0* pItem;                      // 0x00
    void* p08;                                  // 0x08
};

struct Owner_1414FB8B0
{
    char pad00[0x90];
    Entry_1414FB8B0* pEntries;                  // 0x90
    unsigned long long nEntries;                // 0x98
};

// 0x00000001414FB8B0
bool sub_00000001414FB8B0(Owner_1414FB8B0* pOwner)
{
    for (Entry_1414FB8B0* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
    {
        if (!pEntry->pItem->IsReady())
            return false;
    }
    return true;
}
