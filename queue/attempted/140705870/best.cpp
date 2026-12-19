struct Allocator_140705870;
typedef void* (*AllocFn_140705870)(Allocator_140705870* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140705870
{
    void* pfnSlot0;
    AllocFn_140705870 pfnAlloc;             // 0x08
};
struct Allocator_140705870
{
    AllocatorVtbl_140705870* pVtbl;
};

Allocator_140705870* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

// A 24-byte entry whose two pointers move with it.
struct Entry_140705870
{
    int nValue;                             // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10

    Entry_140705870(Entry_140705870&& tFrom)
        : nValue(tFrom.nValue), pFirst(tFrom.pFirst), pSecond(tFrom.pSecond)
    {
        tFrom.pFirst = nullptr;
        tFrom.pSecond = nullptr;
    }

    Entry_140705870& operator=(Entry_140705870&& tFrom)
    {
        nValue = tFrom.nValue;
        pFirst = tFrom.pFirst;
        pSecond = tFrom.pSecond;
        tFrom.pFirst = nullptr;
        tFrom.pSecond = nullptr;
        return *this;
    }
};


inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

inline void ConstructInPlace(Entry_140705870& rDest, Entry_140705870&& rSource)
{
    ::new (static_cast<void*>(&rDest)) Entry_140705870(static_cast<Entry_140705870&&>(rSource));
}

struct Array_140705870
{
    Entry_140705870* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_140705870(Array_140705870&& tFrom);
};

// Moves the array: takes the storage when it is ours, otherwise moves each entry into new storage.
// 0x0000000140705870
Array_140705870::Array_140705870(Array_140705870&& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    Entry_140705870* pSource = tFrom.pData;
    if (tFrom.nCapacity >= 0)
    {
        pData = pSource;
        nSize = tFrom.nSize;
        nCapacity = tFrom.nCapacity & 0x7FFFFFFFFFFFFFFF;
        tFrom.nCapacity &= 0x8000000000000000;
        tFrom.pData = nullptr;
        tFrom.nSize = 0;
        return;
    }
    Entry_140705870* pEnd = pSource + tFrom.nSize;
    long long nCount = pEnd - pSource;
    Allocator_140705870* pAllocator = sub_0000000140BB4BD0();
    AllocFn_140705870 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_140705870* pDest = (Entry_140705870*)pfnAlloc(pAllocator, nCount * sizeof(Entry_140705870), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (; pSource != pEnd; ++pSource, ++pDest)
        ConstructInPlace(*pDest, static_cast<Entry_140705870&&>(*pSource));
    nSize = nCount;
}
