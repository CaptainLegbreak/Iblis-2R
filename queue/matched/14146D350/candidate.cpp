// Calls virtual slot 5 with the value on every listener in the owner's list.

struct Listener_14146D350
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5(void* pValue);
    virtual void slot6();
    virtual void slot7();
};

struct Entry_14146D350
{
    Listener_14146D350* pListener;                 // 0x00
    void* pUnk08;                           // 0x08
};

struct Owner_14146D350
{
    char aUnk00[0x90];
    Entry_14146D350* pEntries;                     // 0x90
    unsigned long long nEntries;            // 0x98
};

// 0x000000014146D350
void sub_000000014146D350(Owner_14146D350* pOwner, void* pValue)
{
    for (Entry_14146D350* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
        pEntry->pListener->slot5(pValue);
}
