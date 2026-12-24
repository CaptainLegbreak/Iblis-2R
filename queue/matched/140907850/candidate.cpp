// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_140907850
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_140907850
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void sub_00000001407D2E40();   // 0x00000001407D2E40
    void sub_0000000140510050(List_140907850* pOther);   // 0x0000000140510050

    __forceinline void Take(List_140907850* pOther)
    {
        if (this != pOther)
        {
            sub_00000001407D2E40();
            sub_0000000140510050(pOther);
        }
    }
};
struct Entry_140907850
{
    int nKey;                               // 0x00
    List_140907850 tList;                   // 0x08

    __forceinline void Take(Entry_140907850* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_140907850
{
    Entry_140907850* pFirst;
    Entry_140907850* pMemory;
    Entry_140907850* pLast;
};
struct Table_140907850
{
    Entry_140907850* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_140907850 Open(Entry_140907850* pWhere, unsigned long long nCount);
    Gap_140907850 sub_0000000140907850(Entry_140907850* pWhere);   // 0x0000000140907850
};
void* sub_00000001409070C0(Table_140907850* pThis, unsigned long long nRequired);   // 0x00000001409070C0
// iblis: differs the same function, seen through the types this unit names
Entry_140907850* sub_0000000140907240(Entry_140907850* pFirst, Entry_140907850* pLast, Entry_140907850* pDest);   // 0x0000000140907240
// iblis: differs the same function, seen through the types this unit names

__forceinline void MoveBackward(Entry_140907850* pFirst, Entry_140907850* pLast, Entry_140907850* pTo)
{
    while (pLast != pFirst)
        (--pTo)->Take(--pLast);
}
Gap_140907850 Table_140907850::Open(Entry_140907850* pWhere, unsigned long long nCount)
{
    Gap_140907850 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    const unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140907240(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pMemory = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            sub_0000000140907240(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pMemory = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Entry_140907850* const pNew = static_cast<Entry_140907850*>(sub_00000001409070C0(this, nNew));
        Entry_140907850* const pFirst = sub_0000000140907240(pData, pWhere, pNew);
        sub_0000000140907240(pWhere, pData + nOld, pFirst + nCount);
        Entry_140907850* const pEnd = pData + nOld;
        for (Entry_140907850* p = pData; p != pEnd; ++p)
            p->tList.sub_00000001407D2E40();
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_140907850*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x0000000140907850
Gap_140907850 Table_140907850::sub_0000000140907850(Entry_140907850* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}
