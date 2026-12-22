// Source/Fog/fixed_vector.h: copy assignment of a fixed_vector of 0x128-byte entries (two strings and their settings).
struct Entry_140C2E170;
struct IAllocator_140C2E170;
struct AllocatorVtbl_140C2E170
{
    void* pfnSlot0;
    void* (*pfnAllocate)(IAllocator_140C2E170* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(IAllocator_140C2E170* pThis, void* pMemory);
};
struct IAllocator_140C2E170
{
    AllocatorVtbl_140C2E170* pVtbl;
};
IAllocator_140C2E170* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in 0x00000001400A77F0

Entry_140C2E170* sub_0000000140C2E330(const Entry_140C2E170* pFirst, const Entry_140C2E170* pLast, Entry_140C2E170* pDest);   // 0x0000000140C2E330
// iblis: differs this unit's own view of the 0x128-byte entry; same registers and sizes
void sub_0000000140C0B070(Entry_140C2E170* pFirst, Entry_140C2E170* pLast);   // 0x0000000140C0B070
// iblis: differs this unit's own view of the 0x128-byte entry; same registers and sizes
Entry_140C2E170* sub_0000000140C2E450(Entry_140C2E170* pThis, const Entry_140C2E170* pOther);   // 0x0000000140C2E450
// iblis: differs this unit's own view of the types; same registers and sizes

struct Entry_140C2E170
{
    char aData[0x128];
};

inline void FreeMemory(void* pMemory)
{
    IAllocator_140C2E170* pAllocator = sub_0000000140BB4BD0();
    pAllocator->pVtbl->pfnFree(pAllocator, pMemory);
}

struct FixedVector_140C2E170
{
    Entry_140C2E170* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    FixedVector_140C2E170& operator=(const FixedVector_140C2E170& tOther);
};

// 0x0000000140C2E170
FixedVector_140C2E170& FixedVector_140C2E170::operator=(const FixedVector_140C2E170& tOther)
{
    if (this == &tOther)
        return *this;
    if (tOther.nSize <= nSize)
    {
        Entry_140C2E170* pEnd = sub_0000000140C2E330(tOther.pData, tOther.pData + tOther.nSize, pData);
        sub_0000000140C0B070(pEnd, pData + nSize);
        nSize = tOther.nSize;
    }
    else if (tOther.nSize <= nCapacity)
    {
        Entry_140C2E170* pOut = sub_0000000140C2E330(tOther.pData, tOther.pData + nSize, pData);
        for (const Entry_140C2E170 *pSrc = tOther.pData + nSize, *pLast = tOther.pData + tOther.nSize; pSrc != pLast; ++pOut, ++pSrc)
            sub_0000000140C2E450(pOut, pSrc);
        nSize = tOther.nSize;
    }
    else
    {
        sub_0000000140C0B070(pData, pData + nSize);
        if (!bNotOwned)
        {
            FreeMemory(pData);
            pData = nullptr;
        }
        unsigned long long nCount = tOther.nSize;
        IAllocator_140C2E170* pAllocator = sub_0000000140BB4BD0();
        auto pfnAllocate = pAllocator->pVtbl->pfnAllocate;
        Entry_140C2E170* pNew = static_cast<Entry_140C2E170*>(pfnAllocate(pAllocator, nCount * sizeof(Entry_140C2E170), 8));
        Entry_140C2E170* pOut = pNew;
        for (const Entry_140C2E170 *pSrc = tOther.pData, *pLast = tOther.pData + tOther.nSize; pSrc != pLast; ++pOut, ++pSrc)
            sub_0000000140C2E450(pOut, pSrc);
        nSize = tOther.nSize;
        nCapacity = tOther.nSize;
        bNotOwned = 0;
        pData = pNew;
    }
    return *this;
}
