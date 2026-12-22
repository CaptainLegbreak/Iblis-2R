struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1408D77E0
{
    char aData[0x68];
};
void sub_00000001408D77E0(Object_1408D77E0* pValue);   // 0x00000001408D77E0

struct Entry_1408D74E0
{
    unsigned long long nKey;             // 0x00
    Object_1408D77E0 tValue;             // 0x08

    __forceinline ~Entry_1408D74E0() { sub_00000001408D77E0(&tValue); }
};

struct Table_1408D74E0
{
    Entry_1408D74E0* pEntries;           // 0x00
    unsigned long long nCount;           // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;
};

extern Table_1408D74E0 g_0000000141E4EA60;   // 0x0000000141E4EA60
void* sub_00000001408D7470(void* pThis, unsigned long long nMin);   // 0x00000001408D7470
void sub_00000001408D7600(Entry_1408D74E0* pFirst, Entry_1408D74E0* pLast, Entry_1408D74E0* pTo);   // 0x00000001408D7600

// Makes room for at least nMin entries in the sorted global table.
// 0x00000001408D71D0
void sub_00000001408D71D0(void* pThis, unsigned long long nMin)
{
    Table_1408D74E0* pTable = &g_0000000141E4EA60;
    if (nMin <= pTable->nCapacity)
        return;
    Entry_1408D74E0* pNew = static_cast<Entry_1408D74E0*>(sub_00000001408D7470(pThis, nMin));
    sub_00000001408D7600(pTable->pEntries, pTable->pEntries + pTable->nCount, pNew);
    Entry_1408D74E0* pEnd = pTable->pEntries + pTable->nCount;
    for (Entry_1408D74E0* p = pTable->pEntries; p != pEnd; ++p)
        p->~Entry_1408D74E0();
    if (!pTable->bNotOwned)
    {
        Entry_1408D74E0* pOld = pTable->pEntries;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    pTable->pEntries = pNew;
    pTable->bNotOwned = 0;
}
