// finds a key's entry in a sorted table, inserting an empty one in order when the key is new
struct Object_14091A9E0;
struct IMemory_14093FD50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_14093FD50* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names
void sub_000000014091A9E0(Object_14091A9E0* pObject);   // 0x000000014091A9E0
// iblis: differs the same function, seen through the types this unit names
struct IAllocator_14093FD50
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_14093FD50
{
    Object_14091A9E0** pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    List_14093FD50() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline void Drop()
    {
        Object_14091A9E0** p = pData;
        Object_14091A9E0** const pEnd = p + nSize;
        for (; p != pEnd; ++p)
            if (*p)
                sub_000000014091A9E0(*p);
    }
    __forceinline ~List_14093FD50()
    {
        Drop();
        if (nCapacity >= 0)
            sub_0000000140B3AC60()->Free(pData);
    }
    __forceinline void Take(List_14093FD50* pOther)
    {
        if (this != pOther)
        {
            Drop();
            if (nCapacity >= 0)
            {
                void* const pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            sub_0000000140510050(pOther);
        }
    }
    __declspec(noalias) void sub_0000000140510050(List_14093FD50* pOther);   // 0x0000000140510050

    __forceinline void Clear()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};
struct Entry_14093FD50
{
    int nKey;                               // 0x00
    List_14093FD50 tList;                   // 0x08

    Entry_14093FD50() : nKey(0) {}
    __forceinline void Clear()
    {
        nKey = 0;
        tList.Clear();
    }
    __forceinline void Take(Entry_14093FD50* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
    Entry_14093FD50* sub_0000000140940410(Entry_14093FD50* pOther);   // 0x0000000140940410
    __forceinline void Make(Entry_14093FD50* pOther)
    {
        nKey = pOther->nKey;
        tList.Clear();
        tList.sub_0000000140510050(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_14093FD50
{
    Entry_14093FD50* pFirst;
    Entry_14093FD50* pMemory;
    Entry_14093FD50* pLast;
};
namespace
{
struct Table_14093FD50
{
    Entry_14093FD50* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_14093FD50 Open(Entry_14093FD50* pWhere, unsigned long long nCount);
    __declspec(noinline) Gap_14093FD50 sub_00000001409404C0(Entry_14093FD50* pWhere);   // 0x00000001409404C0

    void sub_0000000140906BC0(unsigned long long nWanted);   // 0x0000000140906BC0

    __forceinline Entry_14093FD50* Place(const int& nKey)
    {
        Entry_14093FD50* pLower = pData;
        Entry_14093FD50* const pEnd = pData + nSize;
        Entry_14093FD50* pLast = pLower + nSize;
        while (pLower != pLast)
        {
            Entry_14093FD50* const pMiddle = pLower + (pLast - pLower) / 2;
            if (pMiddle->nKey < nKey)
                pLower = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        if (pLower == pEnd)
        {
            if (nSize == nCapacity)
                sub_0000000140906BC0(nCapacity + 1);
            Entry_14093FD50* const pNew = &pData[nSize];
            pNew->Clear();
            ++nSize;
            return pNew;
        }
        if (nKey >= pLower->nKey)
            return pLower;
        const long long nOffset = (char*)pLower - (char*)pData;
        const Gap_14093FD50 tGap = sub_00000001409404C0(pLower);
        Entry_14093FD50* const pLive = tGap.pFirst;
        Entry_14093FD50* const pMemory = tGap.pMemory;
        if (pLive == pMemory)
        {
            pMemory->Clear();
        }
        else
        {
            Entry_14093FD50 tEntry;
            pLive->Take(&tEntry);
        }
        return &pData[nOffset >> 5];
    }
};
}
void* sub_00000001409070C0(Table_14093FD50* pThis, unsigned long long nRequired);   // 0x00000001409070C0
// iblis: differs the same function, seen through the types this unit names
Entry_14093FD50* sub_0000000140907240(Entry_14093FD50* pFirst, Entry_14093FD50* pLast, Entry_14093FD50* pDest);   // 0x0000000140907240
// iblis: differs the same function, seen through the types this unit names

void sub_00000001409071A0(Entry_14093FD50* pFirst, Entry_14093FD50* pLast);   // 0x00000001409071A0
// iblis: differs the same function, seen through the types this unit names
__forceinline Entry_14093FD50* MoveRange(Entry_14093FD50* pFirst, Entry_14093FD50* pLast, Entry_14093FD50* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        pTo->Make(pFirst);
    return pTo;
}
__forceinline void MoveBackward(Entry_14093FD50* pFirst, Entry_14093FD50* pLast, Entry_14093FD50* pTo)
{
    while (pLast != pFirst)
        (--pTo)->sub_0000000140940410(--pLast);
}
Gap_14093FD50 Table_14093FD50::Open(Entry_14093FD50* pWhere, unsigned long long nCount)
{
    Gap_14093FD50 tGap;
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
        Entry_14093FD50* const pNew = static_cast<Entry_14093FD50*>(sub_00000001409070C0(this, nNew));
        Entry_14093FD50* const pFirst = sub_0000000140907240(pData, pWhere, pNew);
        sub_0000000140907240(pWhere, pData + nOld, pFirst + nCount);
        sub_00000001409071A0(pData, pData + nOld);
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_14093FD50*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x00000001409404C0
Gap_14093FD50 Table_14093FD50::sub_00000001409404C0(Entry_14093FD50* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}

// 0x000000014093FD50
Entry_14093FD50* sub_000000014093FD50(Table_14093FD50* pThis, const int* pKey)
{
    return pThis->Place(*pKey);
}
