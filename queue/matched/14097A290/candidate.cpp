// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_14097A290
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_14097A290
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void sub_0000000140843FB0();   // 0x0000000140843FB0
    void sub_000000014057EA60(List_14097A290* pOther);   // 0x000000014057EA60

    __forceinline void Take(List_14097A290* pOther)
    {
        if (this != pOther)
        {
            sub_0000000140843FB0();
            sub_000000014057EA60(pOther);
        }
    }
};
struct Entry_14097A290
{
    int nKey;                               // 0x00
    List_14097A290 tList;                   // 0x08

    __forceinline void Take(Entry_14097A290* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_14097A290
{
    Entry_14097A290* pFirst;
    Entry_14097A290* pMemory;
    Entry_14097A290* pLast;
};
struct Table_14097A290
{
    Entry_14097A290* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_14097A290 Open(Entry_14097A290* pWhere, unsigned long long nCount);
    Gap_14097A290 sub_000000014097A290(Entry_14097A290* pWhere);   // 0x000000014097A290
};
void* sub_0000000140979A90(Table_14097A290* pThis, unsigned long long nRequired);   // 0x0000000140979A90
// iblis: differs the same function, seen through the types this unit names
Entry_14097A290* sub_0000000140979C80(Entry_14097A290* pFirst, Entry_14097A290* pLast, Entry_14097A290* pDest);   // 0x0000000140979C80
// iblis: differs the same function, seen through the types this unit names

__forceinline void MoveBackward(Entry_14097A290* pFirst, Entry_14097A290* pLast, Entry_14097A290* pTo)
{
    while (pLast != pFirst)
        (--pTo)->Take(--pLast);
}
Gap_14097A290 Table_14097A290::Open(Entry_14097A290* pWhere, unsigned long long nCount)
{
    Gap_14097A290 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    const unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140979C80(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pMemory = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            sub_0000000140979C80(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pMemory = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Entry_14097A290* const pNew = static_cast<Entry_14097A290*>(sub_0000000140979A90(this, nNew));
        Entry_14097A290* const pFirst = sub_0000000140979C80(pData, pWhere, pNew);
        sub_0000000140979C80(pWhere, pData + nOld, pFirst + nCount);
        Entry_14097A290* const pEnd = pData + nOld;
        for (Entry_14097A290* p = pData; p != pEnd; ++p)
            p->tList.sub_0000000140843FB0();
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_14097A290*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x000000014097A290
Gap_14097A290 Table_14097A290::sub_000000014097A290(Entry_14097A290* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}
