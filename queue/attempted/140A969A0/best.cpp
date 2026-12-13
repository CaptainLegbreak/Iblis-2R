struct Entry_140A969A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Check();
};

struct List_140A969A0
{
    char pad00[0x18];
    Entry_140A969A0** ppEntries;            // 0x18
    int nCount;                             // 0x20
};

// Checks every entry from the last to the first; false as soon as one fails.
// 0x0000000140A969A0
bool sub_0000000140A969A0(List_140A969A0* pList)
{
    for (long long i = pList->nCount - 1; i >= 0; --i)
    {
        if (!pList->ppEntries[i]->Check())
        {
            return false;
        }
    }

    return true;
}
