struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1408662E0
{
    char aData[0x68];
};
void sub_00000001408662E0(Object_1408662E0* pValue);   // 0x00000001408662E0

struct Entry_140865FE0
{
    unsigned long long nKey;             // 0x00
    Object_1408662E0 tValue;             // 0x08

    __forceinline ~Entry_140865FE0() { sub_00000001408662E0(&tValue); }
};

struct Table_140865FE0
{
    Entry_140865FE0* pEntries;           // 0x00
    unsigned long long nCount;           // 0x08
    unsigned long long nCapacity : 63;   // 0x10
    unsigned long long bNotOwned : 1;
};

extern Table_140865FE0 g_0000000141D5F7B0;   // 0x0000000141D5F7B0
void* sub_0000000140865F70(void* pThis, unsigned long long nMin);   // 0x0000000140865F70
void sub_0000000140866100(Entry_140865FE0* pFirst, Entry_140865FE0* pLast, Entry_140865FE0* pTo);   // 0x0000000140866100

// Makes room for at least nMin entries in the sorted global table.
// 0x0000000140865CD0
void sub_0000000140865CD0(void* pThis, unsigned long long nMin)
{
    Table_140865FE0* pTable = &g_0000000141D5F7B0;
    if (nMin <= pTable->nCapacity)
        return;
    Entry_140865FE0* pNew = static_cast<Entry_140865FE0*>(sub_0000000140865F70(pThis, nMin));
    sub_0000000140866100(pTable->pEntries, pTable->pEntries + pTable->nCount, pNew);
    Entry_140865FE0* pEnd = pTable->pEntries + pTable->nCount;
    for (Entry_140865FE0* p = pTable->pEntries; p != pEnd; ++p)
        p->~Entry_140865FE0();
    if (!pTable->bNotOwned)
    {
        Entry_140865FE0* pOld = pTable->pEntries;
        sub_0000000140B3AC60()->Free(pOld);
    }
    pTable->pEntries = pNew;
    pTable->bNotOwned = 0;
}
