typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t, void* pWhere) noexcept { return pWhere; }

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Owned_1406AE670
{
    void* pData;

    Owned_1406AE670(Owned_1406AE670&& other) noexcept : pData(other.pData) { other.pData = 0; }
    ~Owned_1406AE670()
    {
        if (pData)
            g_0000000141A87F18.Free(pData);
    }
};

struct Entry_1406AE670
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    Owned_1406AE670 tOwned;                 // 0x10
    bool bFlag;                             // 0x18

    Entry_1406AE670(Entry_1406AE670&& other) noexcept = default;
};

__forceinline void UninitializedMove_1406AE670(Entry_1406AE670* pFirst, Entry_1406AE670* pLast, Entry_1406AE670* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Entry_1406AE670(static_cast<Entry_1406AE670&&>(*pFirst));
}

__forceinline void DestroyRange_1406AE670(Entry_1406AE670* pFirst, Entry_1406AE670* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_1406AE670();
}

struct Vector_1406AE670
{
    Entry_1406AE670* pData;                 // 0x00
    size_t nCount;                          // 0x08
    size_t nCapacity : 63;                  // 0x10
    size_t bNotOwned : 1;                   //       the storage belongs to someone else

    __forceinline void Grow(size_t nNeeded)
    {
        size_t nGrowth = nCapacity + nCapacity / 2 >= nNeeded ? nCapacity / 2 : nNeeded - nCapacity;
        size_t nNew = nCapacity + nGrowth;
        nCapacity = nNew;
        Entry_1406AE670* pNew = (Entry_1406AE670*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1406AE670), 0x10);
        UninitializedMove_1406AE670(pData, pData + nCount, pNew);
        DestroyRange_1406AE670(pData, pData + nCount);
        Entry_1406AE670* pOld = pData;
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pOld);
        bNotOwned = 0;
        pData = pNew;
    }
};

// Appends an entry by moving it in, growing the storage by half when it is full. The source may live inside the
// vector itself, so its index is taken first and it is moved from its new place after a grow.
// 0x00000001406AE670
void sub_00000001406AE670(Vector_1406AE670* pVector, Entry_1406AE670* pValue)
{
    size_t nIndex = pValue - pVector->pData;
    if (pVector->nCount == pVector->nCapacity)
    {
        size_t nNeeded = pVector->nCapacity + 1;
        if (nNeeded > pVector->nCapacity)
            pVector->Grow(nNeeded);
    }
    Entry_1406AE670* pSlot = pVector->pData + pVector->nCount;
    if (nIndex < pVector->nCount)
        new (pSlot) Entry_1406AE670(static_cast<Entry_1406AE670&&>(pVector->pData[nIndex]));
    else
        new (pSlot) Entry_1406AE670(static_cast<Entry_1406AE670&&>(*pValue));
    ++pVector->nCount;
}
