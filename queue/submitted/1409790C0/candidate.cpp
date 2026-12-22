// a sorted table's operator[]: the key's list of references, inserted in order when the key is new
struct IAllocator_1409790C0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

// A list of counted references; the top bit of the capacity says the memory is not its own.
struct List_1409790C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    List_1409790C0() : pData(nullptr), nSize(0), nCapacity(0) {}
    __forceinline ~List_1409790C0() { sub_0000000140843FB0(); }
    void sub_0000000140843FB0();   // 0x0000000140843FB0
    void sub_000000014057EA60(List_1409790C0* pOther);   // 0x000000014057EA60

    __forceinline void Take(List_1409790C0* pOther)
    {
        if (this != pOther)
        {
            sub_0000000140843FB0();
            sub_000000014057EA60(pOther);
        }
    }
};
struct Entry_1409790C0
{
    int nKey;                               // 0x00
    List_1409790C0 tList;                   // 0x08

    Entry_1409790C0() : nKey(0) {}
    __forceinline void Clear()
    {
        nKey = 0;
        tList.pData = nullptr;
        tList.nSize = 0;
        tList.nCapacity = 0;
    }
    __forceinline void Take(Entry_1409790C0* pOther)
    {
        nKey = pOther->nKey;
        tList.Take(&pOther->tList);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_1409790C0
{
    Entry_1409790C0* pFirst;
    Entry_1409790C0* pMemory;
    Entry_1409790C0* pLast;
};
namespace
{
struct Table_1409790C0
{
    Entry_1409790C0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_1409790C0 Open(Entry_1409790C0* pWhere, unsigned long long nCount);
    __declspec(noinline) Gap_1409790C0 sub_000000014097A290(Entry_1409790C0* pWhere);   // 0x000000014097A290
    void sub_0000000140979630(unsigned long long nWanted);   // 0x0000000140979630

    __forceinline List_1409790C0& At(const int& nKey)
    {
        Entry_1409790C0* pLower = pData;
        Entry_1409790C0* const pEnd = pData + nSize;
        Entry_1409790C0* pLast = pLower + nSize;
        while (pLower != pLast)
        {
            Entry_1409790C0* pMiddle = pLower + (pLast - pLower) / 2;
            if (pMiddle->nKey < nKey)
                pLower = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        Entry_1409790C0* pWhere;
        if (pLower == pEnd)
        {
            if (nSize == nCapacity)
                sub_0000000140979630(nCapacity + 1);
            pWhere = &pData[nSize];
            pWhere->Clear();
            ++nSize;
        }
        else if (pWhere = pLower, nKey < pLower->nKey)
        {
            const long long nOffset = (char*)pLower - (char*)pData;
            const Gap_1409790C0 tGap = sub_000000014097A290(pLower);
            Entry_1409790C0* const pLive = tGap.pFirst;
            Entry_1409790C0* const pMemory = tGap.pMemory;
            if (pLive == pMemory)
            {
                pMemory->Clear();
            }
            else
            {
                Entry_1409790C0 tEntry;
                pLive->Take(&tEntry);
            }
            pWhere = &pData[nOffset >> 5];
        }
        pWhere->nKey = nKey;
        return pWhere->tList;
    }
};
}
void* sub_0000000140979A90(Table_1409790C0* pThis, unsigned long long nRequired);   // 0x0000000140979A90
// iblis: differs the same function, seen through the types this unit names
Entry_1409790C0* sub_0000000140979C80(Entry_1409790C0* pFirst, Entry_1409790C0* pLast, Entry_1409790C0* pDest);   // 0x0000000140979C80
// iblis: differs the same function, seen through the types this unit names

__forceinline void MoveBackward(Entry_1409790C0* pFirst, Entry_1409790C0* pLast, Entry_1409790C0* pTo)
{
    while (pLast != pFirst)
        (--pTo)->Take(--pLast);
}
Gap_1409790C0 Table_1409790C0::Open(Entry_1409790C0* pWhere, unsigned long long nCount)
{
    Gap_1409790C0 tGap;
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
        Entry_1409790C0* const pNew = static_cast<Entry_1409790C0*>(sub_0000000140979A90(this, nNew));
        Entry_1409790C0* const pFirst = sub_0000000140979C80(pData, pWhere, pNew);
        sub_0000000140979C80(pWhere, pData + nOld, pFirst + nCount);
        Entry_1409790C0* const pEnd = pData + nOld;
        for (Entry_1409790C0* p = pData; p != pEnd; ++p)
            p->tList.sub_0000000140843FB0();
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_1409790C0*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x000000014097A290
Gap_1409790C0 Table_1409790C0::sub_000000014097A290(Entry_1409790C0* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}

// 0x00000001409790C0
List_1409790C0* sub_00000001409790C0(Table_1409790C0* pThis, const int* pKey)
{
    return &pThis->At(*pKey);
}
