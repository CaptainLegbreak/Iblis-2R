// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_14089CBA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_14089CBA0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline void Free()
    {
        if (*(long long*)((char*)this + 0x10) >= 0)
        {
            if (pData)
                reinterpret_cast<IAllocator_14089CBA0*>(&g_0000000141C1DCD0)->Free(pData);
            pData = nullptr;
        }
    }
    void sub_000000014089CD70(List_14089CBA0* pOther);   // 0x000000014089CD70

    __forceinline void Take(List_14089CBA0* pOther)
    {
        if (this != pOther)
        {
            Free();
            sub_000000014089CD70(pOther);
        }
    }
};
struct Entry_14089CBA0
{
    int nKey;                               // 0x00
    List_14089CBA0 tList;                   // 0x08
    char aInline[0x20];                     // 0x20

    __forceinline void Take(Entry_14089CBA0* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_14089CBA0
{
    Entry_14089CBA0* pFirst;
    Entry_14089CBA0* pMemory;
    Entry_14089CBA0* pLast;
};
struct Table_14089CBA0
{
    Entry_14089CBA0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_14089CBA0 Open(Entry_14089CBA0* pWhere, unsigned long long nCount);
    Gap_14089CBA0 sub_000000014089CBA0(Entry_14089CBA0* pWhere);
};
struct Element_14089C900;
void sub_000000014089C900(Element_14089C900* pFirst, Element_14089C900* pLast);   // 0x000000014089C900
struct Array_14089CE90;
void* sub_000000014089CE90(Array_14089CE90* pThis, unsigned long long nRequired);   // 0x000000014089CE90
void* sub_000000014089CF00(Element_14089C900* pFirst, Element_14089C900* pLast, void* pDest);   // 0x000000014089CF00
// iblis: differs it returns the end of the new range (rax is used after the call here); the other unit does not use it

// What the two element functions do, on this table's own entries.
__forceinline void DestroyRange(Entry_14089CBA0* pFirst, Entry_14089CBA0* pLast) { sub_000000014089C900(reinterpret_cast<Element_14089C900*>(pFirst), reinterpret_cast<Element_14089C900*>(pLast)); }
__forceinline Entry_14089CBA0* MoveRange(Entry_14089CBA0* pFirst, Entry_14089CBA0* pLast, Entry_14089CBA0* pDest)
{
    return static_cast<Entry_14089CBA0*>(sub_000000014089CF00(reinterpret_cast<Element_14089C900*>(pFirst), reinterpret_cast<Element_14089C900*>(pLast), pDest));
}
__forceinline void MoveBackward(Entry_14089CBA0* pFirst, Entry_14089CBA0* pLast, Entry_14089CBA0* pTo)
{
    while (pLast != pFirst)
        (--pTo)->Take(--pLast);
}
__forceinline Gap_14089CBA0 Table_14089CBA0::Open(Entry_14089CBA0* pWhere, unsigned long long nCount)
{
    Gap_14089CBA0 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    const unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            MoveRange(pData + (nOld - nCount), pData + nOld, pData + nOld);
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
        Entry_14089CBA0* const pNew = static_cast<Entry_14089CBA0*>(sub_000000014089CE90(reinterpret_cast<Array_14089CE90*>(this), nNew));
        Entry_14089CBA0* const pFirst = MoveRange(pData, pWhere, pNew);
        MoveRange(pWhere, pData + nOld, pFirst + nCount);
        DestroyRange(pData, pData + nOld);
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_14089CBA0*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x000000014089CBA0
Gap_14089CBA0 Table_14089CBA0::sub_000000014089CBA0(Entry_14089CBA0* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}
