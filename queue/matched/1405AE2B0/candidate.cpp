struct IAllocator_415AEB00;
typedef void* (*AllocFn_1405AE2B0)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct IAllocatorVtbl_1405AE2B0 { void* pSlot0; AllocFn_1405AE2B0 pfnAlloc; };
struct IAllocator_415AEB00
{
    IAllocatorVtbl_1405AE2B0* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Pair_1405AE2B0
{
    void* pFirst;
    void* pSecond;
};

struct Range_1405AE2B0
{
    const Pair_1405AE2B0* pData;        // 0x00
    unsigned long long nCount;          // 0x08

    const Pair_1405AE2B0* begin() const { return pData; }
    const Pair_1405AE2B0* end() const { return pData + nCount; }
};

inline Pair_1405AE2B0* CopyRange_1405AE2B0(const Pair_1405AE2B0* pBegin, const Pair_1405AE2B0* pEnd, Pair_1405AE2B0* pOut)
{
    for (; pBegin != pEnd; ++pBegin, ++pOut)
    {
        pOut->pFirst = pBegin->pFirst;
        pOut->pSecond = pBegin->pSecond;
    }
    return pOut;
}

struct Array_1405AE2B0
{
    Pair_1405AE2B0* pData;              // 0x00
    unsigned long long nCount;          // 0x08
    unsigned long long nCapacity;       // 0x10 (high bit: storage not owned)

    Array_1405AE2B0(const Range_1405AE2B0& tRange);
};

// Copies a range into newly allocated storage.
// 0x00000001405AE2B0
Array_1405AE2B0::Array_1405AE2B0(const Range_1405AE2B0& tRange) : pData(nullptr), nCount(0), nCapacity(0)
{
    const Pair_1405AE2B0* pBegin = tRange.begin();
    const Pair_1405AE2B0* pEnd = tRange.end();
    unsigned long long n = pEnd - pBegin;
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_1405AE2B0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    pData = static_cast<Pair_1405AE2B0*>(pfnAlloc(pAllocator, n * sizeof(Pair_1405AE2B0), 0x10));
    nCapacity = n & 0x7fffffffffffffff;
    CopyRange_1405AE2B0(pBegin, pEnd, pData);
    nCount = n;
}
