// opens a gap for one element in a sorted table: makes room at the place given, growing the storage when it is full
struct IAllocator_140907A20
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
// What a callback holds, in place or on the heap; slot 0 is its destructor.
struct Held_140907A20
{
    virtual void Destroy(unsigned int nFlags);
};
struct Callback_140907340
{
    unsigned long long aWords[5];           // 0x00

    __forceinline void Clear()
    {
        Tagged14005F1C0* const pTagged = (Tagged14005F1C0*)aWords;
        Held_140907A20* pHeld = pTagged->bHeap ? (Held_140907A20*)(pTagged->nValue & ~1ull) : (Held_140907A20*)pTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(pTagged);
        }
    }
    __forceinline void Take(Callback_140907340* pOther)
    {
        Clear();
        sub_000000014007FF80(aWords, pOther->aWords);
    }
};
struct Value_140907340
{
    int nB;                                 // 0x00
    Callback_140907340 tCallback;           // 0x08
};
struct Entry_140907340
{
    int nA;                                 // 0x00
    Value_140907340 tValue;                 // 0x08

    __forceinline void Take(Entry_140907340* pOther)
    {
        nA = pOther->nA;
        tValue.nB = pOther->tValue.nB;
        tValue.tCallback.Take(&pOther->tValue.tCallback);
    }
};
// Where the gap was opened: elements before pMemory are live, the rest is raw memory.
struct Gap_140907A20
{
    Entry_140907340* pFirst;
    Entry_140907340* pMemory;
    Entry_140907340* pLast;
};
struct Table_140907A20
{
    Entry_140907340* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Gap_140907A20 Open(Entry_140907340* pWhere, unsigned long long nCount);
    Gap_140907A20 sub_0000000140907A20(Entry_140907340* pWhere);   // 0x0000000140907A20
};
void* sub_0000000140907130(Table_140907A20* pThis, unsigned long long nRequired);   // 0x0000000140907130
// iblis: differs the same function, seen through the types this unit names
Entry_140907340* sub_0000000140907340(Entry_140907340* pFirst, Entry_140907340* pLast, Entry_140907340* pDest);   // 0x0000000140907340
// iblis: differs the same function, seen through the types this unit names

__forceinline void MoveBackward(Entry_140907340* pFirst, Entry_140907340* pLast, Entry_140907340* pTo)
{
    while (pLast != pFirst)
        (--pTo)->Take(--pLast);
}
Gap_140907A20 Table_140907A20::Open(Entry_140907340* pWhere, unsigned long long nCount)
{
    Gap_140907A20 tGap;
    const unsigned long long nIndex = pWhere - pData;
    const unsigned long long nOld = nSize;
    nSize += nCount;
    const unsigned long long nNew = nSize;
    if (nNew <= nCapacity)
    {
        if (nIndex + nCount < nOld)
        {
            sub_0000000140907340(pData + (nOld - nCount), pData + nOld, pData + nOld);
            MoveBackward(pWhere, pData + (nOld - nCount), pData + nOld);
            tGap.pFirst = pWhere;
            tGap.pMemory = pWhere + nCount;
            tGap.pLast = pWhere + nCount;
        }
        else
        {
            sub_0000000140907340(pWhere, pData + nOld, pData + (nIndex + nCount));
            tGap.pFirst = pWhere;
            tGap.pMemory = pData + nOld;
            tGap.pLast = pData + (nIndex + nCount);
        }
    }
    else
    {
        Entry_140907340* const pNew = static_cast<Entry_140907340*>(sub_0000000140907130(this, nNew));
        Entry_140907340* const pFirst = sub_0000000140907340(pData, pWhere, pNew);
        sub_0000000140907340(pWhere, pData + nOld, pFirst + nCount);
        Entry_140907340* const pEnd = pData + nOld;
        for (Entry_140907340* p = pData; p != pEnd; ++p)
            p->tValue.tCallback.Clear();
        if (*(long long*)((char*)this + 0x10) >= 0 && pData)
            reinterpret_cast<IAllocator_140907A20*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bNotOwned = 0;
        tGap.pFirst = pFirst;
        tGap.pMemory = pFirst;
        tGap.pLast = pFirst + nCount;
    }
    return tGap;
}

// 0x0000000140907A20
Gap_140907A20 Table_140907A20::sub_0000000140907A20(Entry_140907340* pWhere)
{
    unsigned long long n = 1;
    return Open(pWhere, n);
}
