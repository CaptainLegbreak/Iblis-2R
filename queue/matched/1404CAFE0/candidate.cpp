
// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_1404CAFE0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void sub_00000001404CB740(List_1404CAFE0* pOther);   // 0x00000001404CB740

    __forceinline void Clear()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};
struct Key_1404CAFE0
{
    long long nValue;                       // 0x00
};

struct Entry_1404CAFE0
{
    Key_1404CAFE0 tKey;                     // 0x00
    List_1404CAFE0 tList;                   // 0x08

    Entry_1404CAFE0* sub_00000001404CA9E0(Entry_1404CAFE0* pOther);   // 0x00000001404CA9E0
    __forceinline void Make(Entry_1404CAFE0* pOther)
    {
        tKey = pOther->tKey;
        tList.Clear();
        tList.sub_00000001404CB740(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1404CAFE0
{
    Entry_1404CAFE0* pFirst;
    Entry_1404CAFE0* pMemory;
    Entry_1404CAFE0* pLast;
};
struct Table_1404CAFE0
{
    Entry_1404CAFE0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_1404CAFE0 Open(Entry_1404CAFE0* pWhere, const unsigned long long& nCount);
    Gap_1404CAFE0 sub_00000001404CAFE0(Entry_1404CAFE0* pWhere);
};
void* sub_00000001404CB370(Table_1404CAFE0* pThis, unsigned long long nRequired);   // 0x00000001404CB370
// iblis: differs the same function, seen through the types this unit names
Entry_1404CAFE0* sub_00000001404CE2D0(Entry_1404CAFE0* pFirst, Entry_1404CAFE0* pLast, Entry_1404CAFE0* pDest);   // 0x00000001404CE2D0
// iblis: differs the same function, seen through the types this unit names

void sub_00000001404C99A0(Entry_1404CAFE0* pFirst, Entry_1404CAFE0* pLast);   // 0x00000001404C99A0
// iblis: differs the same function, seen through the types this unit names
__forceinline Entry_1404CAFE0* MoveRange(Entry_1404CAFE0* pFirst, Entry_1404CAFE0* pLast, Entry_1404CAFE0* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        pTo->Make(pFirst);
    return pTo;
}
__forceinline void MoveBackward(Entry_1404CAFE0* pFirst, Entry_1404CAFE0* pLast, Entry_1404CAFE0* pTo)
{
    while (pLast != pFirst)
        (--pTo)->sub_00000001404CA9E0(--pLast);
}
__forceinline Gap_1404CAFE0 Table_1404CAFE0::Open(Entry_1404CAFE0* pWhere, const unsigned long long& nCount)
{
    Gap_1404CAFE0 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    const unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_00000001404CE2D0(pData + (nOld - nCount), pData + nOld, pData + nOld);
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
        Entry_1404CAFE0* const pNew = static_cast<Entry_1404CAFE0*>(sub_00000001404CB370(this, nNew));
        Entry_1404CAFE0* const pFirst = sub_00000001404CE2D0(pData, pWhere, pNew);
        sub_00000001404CE2D0(pWhere, pData + nOld, pFirst + nCount);
        sub_00000001404C99A0(pData, pData + nOld);
        if (!bNotOwned)
        {
            Entry_1404CAFE0* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}


// 0x00000001404CAFE0
Gap_1404CAFE0 Table_1404CAFE0::sub_00000001404CAFE0(Entry_1404CAFE0* pWhere)
{
    return Open(pWhere, 1);
}
