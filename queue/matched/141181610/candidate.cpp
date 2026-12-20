// True when every entry in the list (checked from the last) passes its check; false at the first that fails.
struct Entry_141181610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Check();   // 0x20
};

struct List_141181610
{
    char unk0x00[0x28];
    Entry_141181610** ppEntries;   // 0x28
    int nCount;                    // 0x30
};

// 0x0000000141181610
bool sub_0000000141181610(List_141181610* pList, void* pUnused)
{
    for (long long i = pList->nCount - 1; i >= 0; --i)
    {
        if (!pList->ppEntries[i]->Check())
            return false;
    }
    return true;
}
