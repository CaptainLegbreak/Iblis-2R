// finds a key's entry in a sorted table, inserting an empty one in order when the key is new
struct IAllocator_1409325A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Array_140220930;
void sub_0000000140220930(Array_140220930* pThis, Array_140220930* pOther);   // 0x0000000140220930

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_1409325A0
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
            reinterpret_cast<IAllocator_1409325A0*>(sub_0000000140B3AC60())->Free(pOld);
            pData = nullptr;
        }
    }

    __forceinline void Take(List_1409325A0* pOther)
    {
        if (this != pOther)
        {
            Free();
            sub_0000000140220930(reinterpret_cast<Array_140220930*>(this), reinterpret_cast<Array_140220930*>(pOther));
        }
    }
};
struct Entry_1409325A0
{
    int nKey;                               // 0x00
    List_1409325A0 tList;                   // 0x08

    __forceinline void Clear()
    {
        nKey = 0;
        tList.Clear();
    }

    __forceinline void Take(Entry_1409325A0* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1409325A0
{
    Entry_1409325A0* pFirst;
    Entry_1409325A0* pMemory;
    Entry_1409325A0* pLast;
};
namespace
{
struct Table_1409325A0
{
    Entry_1409325A0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_1409325A0 Open(Entry_1409325A0* pWhere, unsigned long long nCount);
    __declspec(noinline) Gap_1409325A0 sub_00000001409325A0(Entry_1409325A0* pWhere);
    void sub_0000000140906D30(unsigned long long nWanted);   // 0x0000000140906D30
    __forceinline Entry_1409325A0* Place(const int& nKey);
};
}
struct Element_140843D40;
struct Pair_1409072C0;
void sub_0000000140843D40(Element_140843D40* pFirst, Element_140843D40* pLast);   // 0x0000000140843D40
struct Array_00000001409070C0;
void* sub_00000001409070C0(Array_00000001409070C0* pThis, unsigned long long nRequired);   // 0x00000001409070C0
Pair_1409072C0* sub_00000001409072C0(const Pair_1409072C0* pFirst, const Pair_1409072C0* pLast, Pair_1409072C0* pDest);   // 0x00000001409072C0

// What the two element functions do, on this table's own entries.
__forceinline void DestroyRange(Entry_1409325A0* pFirst, Entry_1409325A0* pLast) { sub_0000000140843D40(reinterpret_cast<Element_140843D40*>(pFirst), reinterpret_cast<Element_140843D40*>(pLast)); }
__forceinline Entry_1409325A0* MoveRange(Entry_1409325A0* pFirst, Entry_1409325A0* pLast, Entry_1409325A0* pDest)
{
    return reinterpret_cast<Entry_1409325A0*>(sub_00000001409072C0(reinterpret_cast<Pair_1409072C0*>(pFirst), reinterpret_cast<Pair_1409072C0*>(pLast), reinterpret_cast<Pair_1409072C0*>(pDest)));
}
__forceinline void MoveBackward(Entry_1409325A0* pFirst, Entry_1409325A0* pLast, Entry_1409325A0* pTo)
{
    while (pLast != pFirst)
        (--pTo)->Take(--pLast);
}
__forceinline Gap_1409325A0 Table_1409325A0::Open(Entry_1409325A0* pWhere, unsigned long long nCount)
{
    Gap_1409325A0 tGap;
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
        Entry_1409325A0* const pNew = static_cast<Entry_1409325A0*>(sub_00000001409070C0(reinterpret_cast<Array_00000001409070C0*>(this), nNew));
        Entry_1409325A0* const pFirst = MoveRange(pData, pWhere, pNew);
        MoveRange(pWhere, pData + nOld, pFirst + nCount);
        DestroyRange(pData, pData + nOld);
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_1409325A0*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// Defined here with its body: the link saw what it does with its arguments.
// 0x00000001409325A0
Gap_1409325A0 Table_1409325A0::sub_00000001409325A0(Entry_1409325A0* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}

// An empty entry of its own, whose list is freed at the end.
struct NewEntry_140932250 : Entry_1409325A0
{
    NewEntry_140932250() { Clear(); }
    ~NewEntry_140932250()
    {
        if (*(long long*)&tList.nCapacity >= 0)
            reinterpret_cast<IAllocator_1409325A0*>(sub_0000000140B3AC60())->Free(tList.pData);
    }
};

__forceinline Entry_1409325A0* Table_1409325A0::Place(const int& nKey)
{
    Entry_1409325A0* pLower = pData;
    Entry_1409325A0* const pEnd = pData + nSize;
    Entry_1409325A0* pLast = pLower + nSize;
    while (pLower != pLast)
    {
        Entry_1409325A0* const pMiddle = pLower + (pLast - pLower) / 2;
        if (pMiddle->nKey < nKey)
            pLower = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    if (pLower == pEnd)
    {
        if (nSize == nCapacity)
            sub_0000000140906D30(nCapacity + 1);
        Entry_1409325A0* const pNew = &pData[nSize];
        pNew->Clear();
        ++nSize;
        return pNew;
    }
    if (nKey >= pLower->nKey)
        return pLower;
    const long long nOffset = (char*)pLower - (char*)pData;
    const Gap_1409325A0 tGap = sub_00000001409325A0(pLower);
    Entry_1409325A0* const pLive = tGap.pFirst;
    Entry_1409325A0* const pMemory = tGap.pMemory;
    if (pLive == pMemory)
    {
        pMemory->Clear();
    }
    else
    {
        NewEntry_140932250 tEntry;
        pLive->Take(&tEntry);
    }
    return &pData[nOffset >> 5];
}

// 0x0000000140932250
Entry_1409325A0* sub_0000000140932250(Table_1409325A0* pThis, const int* pKey)
{
    return pThis->Place(*pKey);
}
