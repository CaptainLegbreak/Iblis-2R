// finds a key's entry in a sorted table, inserting an empty one in order when the key is new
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

    __forceinline void Clear()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }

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

    __forceinline void Clear()
    {
        nKey = 0;
        tList.Clear();
    }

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
namespace
{
struct Table_1409A51E0
{
    Entry_1409A51E0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_1409A51E0 Open(Entry_1409A51E0* pWhere, unsigned long long nCount);
    __declspec(noinline) Gap_1409A51E0 sub_00000001409A51E0(Entry_1409A51E0* pWhere);
    void sub_0000000140979700(unsigned long long nWanted);   // 0x0000000140979700
    __forceinline Entry_1409A51E0* Place(const int& nKey);
};
}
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

// Defined here with its body: the link saw what it does with its arguments.
// 0x00000001409A51E0
Gap_1409A51E0 Table_1409A51E0::sub_00000001409A51E0(Entry_1409A51E0* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}

// An empty entry of its own, whose list is freed at the end.
struct NewEntry_1409A4E90 : Entry_1409A51E0
{
    NewEntry_1409A4E90() { Clear(); }
    ~NewEntry_1409A4E90()
    {
        if (*(long long*)&tList.nCapacity >= 0)
            reinterpret_cast<IAllocator_1409A51E0*>(sub_0000000140BB4BD0())->Free(tList.pData);
    }
};

__forceinline Entry_1409A51E0* Table_1409A51E0::Place(const int& nKey)
{
    Entry_1409A51E0* pLower = pData;
    Entry_1409A51E0* const pEnd = pData + nSize;
    Entry_1409A51E0* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Entry_1409A51E0* const pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->nKey < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            sub_0000000140979700(nCapacity + 1);
        Entry_1409A51E0* const pNew = &pData[nSize];
        pNew->Clear();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->nKey)
        return pLower;
    const long long nOffset = (char*)pLower - (char*)pData;
    const Gap_1409A51E0 tGap = sub_00000001409A51E0(pLower);
    Entry_1409A51E0* const pLive = tGap.pFirst;
    Entry_1409A51E0* const pMemory = tGap.pMemory;
    if (pLive == pMemory)
    {
        pMemory->Clear();
    }
    else
    {
        NewEntry_1409A4E90 tEntry;
        pLive->Take(&tEntry);
    }
    return &pData[nOffset >> 5];
}

// 0x00000001409A4E90
Entry_1409A51E0* sub_00000001409A4E90(Table_1409A51E0* pThis, const int* pKey)
{
    return pThis->Place(*pKey);
}
