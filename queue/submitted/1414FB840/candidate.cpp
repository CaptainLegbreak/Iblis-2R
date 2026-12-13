// Calls virtual slot 7 with the value on every listener in the owner's list.

struct Listener_1414FB840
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

struct Entry_1414FB840
{
    Listener_1414FB840* pListener;                 // 0x00
    void* pUnk08;                           // 0x08
};

struct Owner_1414FB840
{
    char aUnk00[0x90];
    Entry_1414FB840* pEntries;                     // 0x90
    unsigned long long nEntries;            // 0x98
};

// 0x00000001414FB840
void sub_00000001414FB840(Owner_1414FB840* pOwner, void* pValue)
{
    for (Entry_1414FB840* pEntry = pOwner->pEntries; pEntry != pOwner->pEntries + pOwner->nEntries; ++pEntry)
        pEntry->pListener->slot7(pValue);
}
