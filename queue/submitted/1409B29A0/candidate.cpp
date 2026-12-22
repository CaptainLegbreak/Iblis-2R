// finds a key's entry in a sorted table, inserting an empty one in order when the key is new
struct Object_14098D5A0;
struct IMemory_1409B29A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1409B29A0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the same function, seen through the types this unit names
void sub_000000014098D5A0(Object_14098D5A0* pObject);   // 0x000000014098D5A0
// iblis: differs the same function, seen through the types this unit names
struct IAllocator_1409B29A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_1409B29A0
{
    Object_14098D5A0** pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    List_1409B29A0() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline void Drop()
    {
        Object_14098D5A0** p = pData;
        Object_14098D5A0** const pEnd = p + nSize;
        for (; p != pEnd; ++p)
            if (*p)
                sub_000000014098D5A0(*p);
    }
    __forceinline ~List_1409B29A0()
    {
        Drop();
        if (nCapacity >= 0)
            sub_0000000140BB4BD0()->Free(pData);
    }
    __forceinline void Take(List_1409B29A0* pOther)
    {
        if (this != pOther)
        {
            Drop();
            if (nCapacity >= 0)
            {
                void* const pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
                pData = nullptr;
            }
            sub_000000014057EA60(pOther);
        }
    }
    __declspec(noalias) void sub_000000014057EA60(List_1409B29A0* pOther);   // 0x000000014057EA60

    __forceinline void Clear()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
    }
};
struct Entry_1409B29A0
{
    int nKey;                               // 0x00
    List_1409B29A0 tList;                   // 0x08

    Entry_1409B29A0() : nKey(0) {}
    __forceinline void Clear()
    {
        nKey = 0;
        tList.Clear();
    }
    __forceinline void Take(Entry_1409B29A0* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
    Entry_1409B29A0* sub_00000001409B3060(Entry_1409B29A0* pOther);   // 0x00000001409B3060
    __forceinline void Make(Entry_1409B29A0* pOther)
    {
        nKey = pOther->nKey;
        tList.Clear();
        tList.sub_000000014057EA60(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1409B29A0
{
    Entry_1409B29A0* pFirst;
    Entry_1409B29A0* pMemory;
    Entry_1409B29A0* pLast;
};
namespace
{
struct Table_1409B29A0
{
    Entry_1409B29A0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_1409B29A0 Open(Entry_1409B29A0* pWhere, unsigned long long nCount);
    __declspec(noinline) Gap_1409B29A0 sub_00000001409B3110(Entry_1409B29A0* pWhere);   // 0x00000001409B3110

    void sub_0000000140979590(unsigned long long nWanted);   // 0x0000000140979590

    __forceinline Entry_1409B29A0* Place(const int& nKey)
    {
        Entry_1409B29A0* pLower = pData;
        Entry_1409B29A0* const pEnd = pData + nSize;
        Entry_1409B29A0* pLast = pLower + nSize;
        while (pLower != pLast)
        {
            Entry_1409B29A0* const pMiddle = pLower + (pLast - pLower) / 2;
            if (pMiddle->nKey < nKey)
                pLower = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        if (pLower == pEnd)
        {
            if (nSize == nCapacity)
                sub_0000000140979590(nCapacity + 1);
            Entry_1409B29A0* const pNew = &pData[nSize];
            pNew->Clear();
            ++nSize;
            return pNew;
        }
        if (nKey >= pLower->nKey)
            return pLower;
        const long long nOffset = (char*)pLower - (char*)pData;
        const Gap_1409B29A0 tGap = sub_00000001409B3110(pLower);
        Entry_1409B29A0* const pLive = tGap.pFirst;
        Entry_1409B29A0* const pMemory = tGap.pMemory;
        if (pLive == pMemory)
        {
            pMemory->Clear();
        }
        else
        {
            Entry_1409B29A0 tEntry;
            pLive->Take(&tEntry);
        }
        return &pData[nOffset >> 5];
    }
};
}
void* sub_0000000140979A90(Table_1409B29A0* pThis, unsigned long long nRequired);   // 0x0000000140979A90
// iblis: differs the same function, seen through the types this unit names
Entry_1409B29A0* sub_0000000140979C80(Entry_1409B29A0* pFirst, Entry_1409B29A0* pLast, Entry_1409B29A0* pDest);   // 0x0000000140979C80
// iblis: differs the same function, seen through the types this unit names

void sub_0000000140979B70(Entry_1409B29A0* pFirst, Entry_1409B29A0* pLast);   // 0x0000000140979B70
// iblis: differs the same function, seen through the types this unit names
__forceinline Entry_1409B29A0* MoveRange(Entry_1409B29A0* pFirst, Entry_1409B29A0* pLast, Entry_1409B29A0* pTo)
{
    for (; pFirst != pLast; ++pFirst, ++pTo)
        pTo->Make(pFirst);
    return pTo;
}
__forceinline void MoveBackward(Entry_1409B29A0* pFirst, Entry_1409B29A0* pLast, Entry_1409B29A0* pTo)
{
    while (pLast != pFirst)
        (--pTo)->sub_00000001409B3060(--pLast);
}
Gap_1409B29A0 Table_1409B29A0::Open(Entry_1409B29A0* pWhere, unsigned long long nCount)
{
    Gap_1409B29A0 tGap;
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
            MoveRange(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pMemory = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Entry_1409B29A0* const pNew = static_cast<Entry_1409B29A0*>(sub_0000000140979A90(this, nNew));
        Entry_1409B29A0* const pFirst = sub_0000000140979C80(pData, pWhere, pNew);
        sub_0000000140979C80(pWhere, pData + nOld, pFirst + nCount);
        sub_0000000140979B70(pData, pData + nOld);
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_1409B29A0*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x00000001409B3110
Gap_1409B29A0 Table_1409B29A0::sub_00000001409B3110(Entry_1409B29A0* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}

// 0x00000001409B29A0
Entry_1409B29A0* sub_00000001409B29A0(Table_1409B29A0* pThis, const int* pKey)
{
    return pThis->Place(*pKey);
}
