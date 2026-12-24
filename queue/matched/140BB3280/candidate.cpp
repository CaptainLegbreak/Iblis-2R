// Source/Fog/fixed_vector.h: copy assignment of a fixed_vector of 0x128-byte entries (two strings and their settings).
struct Entry_140BB3280;
struct IAllocator_140BB3280;
struct AllocatorVtbl_140BB3280
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_140BB3280* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(IAllocator_140BB3280* pThis, void* pMemory);
};
struct IAllocator_140BB3280
{
    AllocatorVtbl_140BB3280* pVtbl;
};
IAllocator_140BB3280* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in 0x0000000140096DD0

Entry_140BB3280* sub_0000000140BB3440(const Entry_140BB3280* pFirst, const Entry_140BB3280* pLast, Entry_140BB3280* pDest);   // 0x0000000140BB3440
// iblis: differs this unit's own view of the 0x128-byte entry; same registers and sizes
void sub_0000000140B903A0(Entry_140BB3280* pFirst, Entry_140BB3280* pLast);   // 0x0000000140B903A0
// iblis: differs this unit's own view of the 0x128-byte entry; same registers and sizes
Entry_140BB3280* sub_0000000140BB3560(Entry_140BB3280* pThis, const Entry_140BB3280* pOther);   // 0x0000000140BB3560
// iblis: differs this unit's own view of the types; same registers and sizes

struct Entry_140BB3280
{
    char aData[0x128];
};

inline void FreeMemory(void* pMemory)
{
    IAllocator_140BB3280* pAllocator = sub_0000000140B3AC60();
    pAllocator->pVtbl->pfnFree(pAllocator, pMemory);
}

struct FixedVector_140BB3280
{
    Entry_140BB3280* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    FixedVector_140BB3280& operator=(const FixedVector_140BB3280& tOther);
};

// 0x0000000140BB3280
FixedVector_140BB3280& FixedVector_140BB3280::operator=(const FixedVector_140BB3280& tOther)
{
    if (this == &tOther)
        return *this;
    if (tOther.nSize <= nSize)
    {
        Entry_140BB3280* pEnd = sub_0000000140BB3440(tOther.pData, tOther.pData + tOther.nSize, pData);
        sub_0000000140B903A0(pEnd, pData + nSize);
        nSize = tOther.nSize;
    }
    else if (tOther.nSize <= nCapacity)
    {
        Entry_140BB3280* pOut = sub_0000000140BB3440(tOther.pData, tOther.pData + nSize, pData);
        for (const Entry_140BB3280 *pSrc = tOther.pData + nSize, *pLast = tOther.pData + tOther.nSize; pSrc != pLast; ++pOut, ++pSrc)
            sub_0000000140BB3560(pOut, pSrc);
        nSize = tOther.nSize;
    }
    else
    {
        sub_0000000140B903A0(pData, pData + nSize);
        if (!bNotOwned)
        {
            FreeMemory(pData);
            pData = nullptr;
        }
        unsigned long long nCount = tOther.nSize;
        IAllocator_140BB3280* pAllocator = sub_0000000140B3AC60();
        auto pfnAllocate = pAllocator->pVtbl->pfnAllocate;
        Entry_140BB3280* pNew = static_cast<Entry_140BB3280*>(pfnAllocate(pAllocator, nCount * sizeof(Entry_140BB3280), 8));
        Entry_140BB3280* pOut = pNew;
        for (const Entry_140BB3280 *pSrc = tOther.pData, *pLast = tOther.pData + tOther.nSize; pSrc != pLast; ++pOut, ++pSrc)
            sub_0000000140BB3560(pOut, pSrc);
        nSize = tOther.nSize;
        nCapacity = tOther.nSize;
        bNotOwned = 0;
        pData = pNew;
    }
    return *this;
}
