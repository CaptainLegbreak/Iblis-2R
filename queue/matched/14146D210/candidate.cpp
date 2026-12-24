// Calls virtual slot 7 with the value on every listener in the owner's list.

struct Listener_14146D210
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7(void* pValue);
};

struct Entry_14146D210
{
    Listener_14146D210* pListener;                 // 0x00
    void* pUnk08;                           // 0x08
};

struct Owner_14146D210
{
    char aUnk00[0x90];
    Entry_14146D210* pEntries;                     // 0x90
    unsigned long long nEntries;            // 0x98
};

// 0x000000014146D210
void sub_000000014146D210(Owner_14146D210* pOwner, void* pValue)
{
    for (Entry_14146D210* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
        pEntry->pListener->slot7(pValue);
}
