// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_1409A51E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Array_140267810;
void sub_0000000140267810(Array_140267810* pThis, Array_140267810* pOther);   // 0x0000000140267810

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_1409A51E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline void Free()
    {
        if (*(long long*)((char*)this + 0x10) >= 0)
        {
            void* const pOld = pData;
            reinterpret_cast<IAllocator_1409A51E0*>(sub_0000000140BB4BD0())->Free(pOld);
            pData = nullptr;
        }
    }

    __forceinline void Take(List_1409A51E0* pOther)
    {
        if (this != pOther)
        {
            Free();
            sub_0000000140267810(reinterpret_cast<Array_140267810*>(this), reinterpret_cast<Array_140267810*>(pOther));
        }
    }
};
struct Entry_1409A51E0
{
    int nKey;                               // 0x00
    List_1409A51E0 tList;                   // 0x08

    __forceinline void Take(Entry_1409A51E0* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1409A51E0
{
    Entry_1409A51E0* pFirst;
    Entry_1409A51E0* pMemory;
    Entry_1409A51E0* pLast;
};
struct Table_1409A51E0
{
    Entry_1409A51E0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_1409A51E0 Open(Entry_1409A51E0* pWhere, unsigned long long nCount);
    Gap_1409A51E0 sub_00000001409A51E0(Entry_1409A51E0* pWhere);
};
struct Element_140979C10;
struct Pair_140979D00;
void sub_0000000140979C10(Element_140979C10* pFirst, Element_140979C10* pLast);   // 0x0000000140979C10
struct Array_0000000140979A90;
void* sub_0000000140979A90(Array_0000000140979A90* pThis, unsigned long long nRequired);   // 0x0000000140979A90
Pair_140979D00* sub_0000000140979D00(const Pair_140979D00* pFirst, const Pair_140979D00* pLast, Pair_140979D00* pDest);   // 0x0000000140979D00

// What the two element functions do, on this table's own entries.
__forceinline void DestroyRange(Entry_1409A51E0* pFirst, Entry_1409A51E0* pLast) { sub_0000000140979C10(reinterpret_cast<Element_140979C10*>(pFirst), reinterpret_cast<Element_140979C10*>(pLast)); }
__forceinline Entry_1409A51E0* MoveRange(Entry_1409A51E0* pFirst, Entry_1409A51E0* pLast, Entry_1409A51E0* pDest)
{
    return reinterpret_cast<Entry_1409A51E0*>(sub_0000000140979D00(reinterpret_cast<Pair_140979D00*>(pFirst), reinterpret_cast<Pair_140979D00*>(pLast), reinterpret_cast<Pair_140979D00*>(pDest)));
}
__forceinline void MoveBackward(Entry_1409A51E0* pFirst, Entry_1409A51E0* pLast, Entry_1409A51E0* pTo)
{
    while (pLast != pFirst)
        (--pTo)->Take(--pLast);
}
__forceinline Gap_1409A51E0 Table_1409A51E0::Open(Entry_1409A51E0* pWhere, unsigned long long nCount)
{
    Gap_1409A51E0 tGap;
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
        Entry_1409A51E0* const pNew = static_cast<Entry_1409A51E0*>(sub_0000000140979A90(reinterpret_cast<Array_0000000140979A90*>(this), nNew));
        Entry_1409A51E0* const pFirst = MoveRange(pData, pWhere, pNew);
        MoveRange(pWhere, pData + nOld, pFirst + nCount);
        DestroyRange(pData, pData + nOld);
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_1409A51E0*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x00000001409A51E0
Gap_1409A51E0 Table_1409A51E0::sub_00000001409A51E0(Entry_1409A51E0* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}
