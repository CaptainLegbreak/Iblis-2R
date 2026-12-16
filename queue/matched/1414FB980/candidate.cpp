// Calls virtual slot 5 with the value on every listener in the owner's list.

struct Listener_1414FB980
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

struct Entry_1414FB980
{
    Listener_1414FB980* pListener;                 // 0x00
    void* pUnk08;                           // 0x08
};

struct Owner_1414FB980
{
    char aUnk00[0x90];
    Entry_1414FB980* pEntries;                     // 0x90
    unsigned long long nEntries;            // 0x98
};

// 0x00000001414FB980
void sub_00000001414FB980(Owner_1414FB980* pOwner, void* pValue)
{
    for (Entry_1414FB980* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
        pEntry->pListener->slot5(pValue);
}
