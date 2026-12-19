struct IAllocator_415AEB00;
typedef void* (*AllocFn_14061DC10)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_14061DC10 { void* pSlot0; AllocFn_14061DC10 pfnAlloc; };
struct IAllocator_415AEB00
{
    IAllocatorVtbl_14061DC10* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Pair_14061DC10
{
    void* pFirst;
    void* pSecond;
};

struct Range_14061DC10
{
    const Pair_14061DC10* pData;        // 0x00
    unsigned long long nCount;          // 0x08

    const Pair_14061DC10* begin() const { return pData; }
    const Pair_14061DC10* end() const { return pData + nCount; }
};

inline Pair_14061DC10* CopyRange_14061DC10(const Pair_14061DC10* pBegin, const Pair_14061DC10* pEnd, Pair_14061DC10* pOut)
{
    for (; pBegin != pEnd; ++pBegin, ++pOut)
    {
        pOut->pFirst = pBegin->pFirst;
        pOut->pSecond = pBegin->pSecond;
    }
    return pOut;
}

struct Array_14061DC10
{
    Pair_14061DC10* pData;              // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity;       // 0x10 (high bit: storage not owned)

    Array_14061DC10(const Range_14061DC10& tRange);
};

// Copies a range into newly allocated storage.
// 0x000000014061DC10
Array_14061DC10::Array_14061DC10(const Range_14061DC10& tRange) : pData(nullptr), nCount(0), nCapacity(0)
{
    const Pair_14061DC10* pBegin = tRange.begin();
    const Pair_14061DC10* pEnd = tRange.end();
    unsigned long long n = pEnd - pBegin;
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_14061DC10 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    pData = static_cast<Pair_14061DC10*>(pfnAlloc(pAllocator, n * sizeof(Pair_14061DC10), 0x10));
    nCapacity = n & 0x7fffffffffffffff;
    CopyRange_14061DC10(pBegin, pEnd, pData);
    nCount = n;
}
