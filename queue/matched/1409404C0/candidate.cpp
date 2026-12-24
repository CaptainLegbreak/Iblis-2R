// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_1409404C0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_1409404C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void sub_0000000140510050(List_1409404C0* pOther);   // 0x0000000140510050

    __forceinline void Clear()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};
struct Entry_1409404C0
{
    int nKey;                               // 0x00
    List_1409404C0 tList;                   // 0x08

    Entry_1409404C0* sub_0000000140940410(Entry_1409404C0* pOther);   // 0x0000000140940410
    __forceinline void Make(Entry_1409404C0* pOther)
    {
        nKey = pOther->nKey;
        tList.Clear();
        tList.sub_0000000140510050(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1409404C0
{
    Entry_1409404C0* pFirst;
    Entry_1409404C0* pMemory;
    Entry_1409404C0* pLast;
};
struct Table_1409404C0
{
    Entry_1409404C0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_1409404C0 Open(Entry_1409404C0* pWhere, unsigned long long nCount);
    Gap_1409404C0 sub_00000001409404C0(Entry_1409404C0* pWhere);   // 0x00000001409404C0
};
void* sub_00000001409070C0(Table_1409404C0* pThis, unsigned long long nRequired);   // 0x00000001409070C0
// iblis: differs the same function, seen through the types this unit names
Entry_1409404C0* sub_0000000140907240(Entry_1409404C0* pFirst, Entry_1409404C0* pLast, Entry_1409404C0* pDest);   // 0x0000000140907240
// iblis: differs the same function, seen through the types this unit names

void sub_00000001409071A0(Entry_1409404C0* pFirst, Entry_1409404C0* pLast);   // 0x00000001409071A0
// iblis: differs the same function, seen through the types this unit names
__forceinline Entry_1409404C0* MoveRange(Entry_1409404C0* pFirst, Entry_1409404C0* pLast, Entry_1409404C0* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        pTo->Make(pFirst);
    return pTo;
}
__forceinline void MoveBackward(Entry_1409404C0* pFirst, Entry_1409404C0* pLast, Entry_1409404C0* pTo)
{
    while (pLast != pFirst)
        (--pTo)->sub_0000000140940410(--pLast);
}
Gap_1409404C0 Table_1409404C0::Open(Entry_1409404C0* pWhere, unsigned long long nCount)
{
    Gap_1409404C0 tGap;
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
            MoveRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pMemory = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Entry_1409404C0* const pNew = static_cast<Entry_1409404C0*>(sub_00000001409070C0(this, nNew));
        Entry_1409404C0* const pFirst = sub_0000000140907240(pData, pWhere, pNew);
        sub_0000000140907240(pWhere, pData + nOld, pFirst + nCount);
        sub_00000001409071A0(pData, pData + nOld);
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_1409404C0*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x00000001409404C0
Gap_1409404C0 Table_1409404C0::sub_00000001409404C0(Entry_1409404C0* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}
