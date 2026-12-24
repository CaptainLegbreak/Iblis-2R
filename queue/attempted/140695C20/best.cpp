struct Allocator_140695C20;
typedef void* (*AllocFn_140695C20)(Allocator_140695C20* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140695C20
{
    void* pfnSlot0;
    AllocFn_140695C20 pfnAlloc;             // 0x08
};
struct Allocator_140695C20
{
    AllocatorVtbl_140695C20* pVtbl;
};

Allocator_140695C20* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give (as 0x14002CC70)

// A 24-byte entry whose two pointers move with it.
struct Entry_140695C20
{
    int nValue;                             // 0x00
    void* pFirst;                           // 0x08
    void* pSecond;                          // 0x10

    Entry_140695C20(Entry_140695C20&& tFrom)
        : nValue(tFrom.nValue), pFirst(tFrom.pFirst), pSecond(tFrom.pSecond)
    {
        tFrom.pFirst = nullptr;
        tFrom.pSecond = nullptr;
    }

    Entry_140695C20& operator=(Entry_140695C20&& tFrom)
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

inline void ConstructInPlace(Entry_140695C20& rDest, Entry_140695C20&& rSource)
{
    ::new (static_cast<void*>(&rDest)) Entry_140695C20(static_cast<Entry_140695C20&&>(rSource));
}

struct Array_140695C20
{
    Entry_140695C20* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10 (top bit: the storage is not ours)

    Array_140695C20(Array_140695C20&& tFrom);
};

// Moves the array: takes the storage when it is ours, otherwise moves each entry into new storage.
// 0x0000000140695C20
Array_140695C20::Array_140695C20(Array_140695C20&& tFrom)
    : pData(nullptr), nSize(0), nCapacity(0)
{
    Entry_140695C20* pSource = tFrom.pData;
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
    Entry_140695C20* pEnd = pSource + tFrom.nSize;
    long long nCount = pEnd - pSource;
    Allocator_140695C20* pAllocator = sub_0000000140B3AC60();
    AllocFn_140695C20 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Entry_140695C20* pDest = (Entry_140695C20*)pfnAlloc(pAllocator, nCount * sizeof(Entry_140695C20), 0x10);
    pData = pDest;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    for (; pSource != pEnd; ++pSource, ++pDest)
        ConstructInPlace(*pDest, static_cast<Entry_140695C20&&>(*pSource));
    nSize = nCount;
}
