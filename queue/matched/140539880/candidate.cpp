
// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_140539880
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void sub_0000000140539FE0(List_140539880* pOther);   // 0x0000000140539FE0

    __forceinline void Clear()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};
struct Key_140539880
{
    long long nValue;                       // 0x00
};

struct Entry_140539880
{
    Key_140539880 tKey;                     // 0x00
    List_140539880 tList;                   // 0x08

    Entry_140539880* sub_0000000140539280(Entry_140539880* pOther);   // 0x0000000140539280
    __forceinline void Make(Entry_140539880* pOther)
    {
        tKey = pOther->tKey;
        tList.Clear();
        tList.sub_0000000140539FE0(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_140539880
{
    Entry_140539880* pFirst;
    Entry_140539880* pMemory;
    Entry_140539880* pLast;
};
struct Table_140539880
{
    Entry_140539880* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_140539880 Open(Entry_140539880* pWhere, const unsigned long long& nCount);
    Gap_140539880 sub_0000000140539880(Entry_140539880* pWhere);
};
void* sub_0000000140539C10(Table_140539880* pThis, unsigned long long nRequired);   // 0x0000000140539C10
// iblis: differs the same function, seen through the types this unit names
Entry_140539880* sub_000000014053CB70(Entry_140539880* pFirst, Entry_140539880* pLast, Entry_140539880* pDest);   // 0x000000014053CB70
// iblis: differs the same function, seen through the types this unit names

void sub_0000000140538240(Entry_140539880* pFirst, Entry_140539880* pLast);   // 0x0000000140538240
// iblis: differs the same function, seen through the types this unit names
__forceinline Entry_140539880* MoveRange(Entry_140539880* pFirst, Entry_140539880* pLast, Entry_140539880* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        pTo->Make(pFirst);
    return pTo;
}
__forceinline void MoveBackward(Entry_140539880* pFirst, Entry_140539880* pLast, Entry_140539880* pTo)
{
    while (pLast != pFirst)
        (--pTo)->sub_0000000140539280(--pLast);
}
__forceinline Gap_140539880 Table_140539880::Open(Entry_140539880* pWhere, const unsigned long long& nCount)
{
    Gap_140539880 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    const unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_000000014053CB70(pData + (nOld - nCount), pData + nOld, pData + nOld);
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
        Entry_140539880* const pNew = static_cast<Entry_140539880*>(sub_0000000140539C10(this, nNew));
        Entry_140539880* const pFirst = sub_000000014053CB70(pData, pWhere, pNew);
        sub_000000014053CB70(pWhere, pData + nOld, pFirst + nCount);
        sub_0000000140538240(pData, pData + nOld);
        if (!bNotOwned)
        {
            Entry_140539880* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}


// 0x0000000140539880
Gap_140539880 Table_140539880::sub_0000000140539880(Entry_140539880* pWhere)
{
    return Open(pWhere, 1);
}
