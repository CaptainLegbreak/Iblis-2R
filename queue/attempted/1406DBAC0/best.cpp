struct Allocator_1406DBAC0;
typedef void* (*AllocFn_1406DBAC0)(Allocator_1406DBAC0* pThis, unsigned long long nSize, unsigned long long nAlign);
typedef void (*FreeFn_1406DBAC0)(Allocator_1406DBAC0* pThis, void* pMemory);
struct AllocatorVtbl_1406DBAC0
{
    void* pfnSlot0;
    AllocFn_1406DBAC0 pfnAlloc;         // 0x08
    void* pfnSlot2;
    void* pfnSlot3;
    FreeFn_1406DBAC0 pfnFree;           // 0x20
};
struct Allocator_1406DBAC0
{
    AllocatorVtbl_1406DBAC0* pVtbl;
};
Allocator_1406DBAC0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

static const unsigned long long LOCAL_FLAG = 0x8000000000000000ull;
static const unsigned long long CAPACITY_MASK = 0x7FFFFFFFFFFFFFFFull;

// An int vector with an inline buffer: the capacity's top bit says the data is not on the heap.
struct IntVector_1406DBAC0
{
    int* pData;                         // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10

    bool IsLocal() const { return nCapacity < 0; }
    unsigned long long Capacity() const { return nCapacity & CAPACITY_MASK; }
    int* begin() { return pData; }
    int* end() { return pData + nSize; }
};

inline int* SwapRanges(int* pFirst, int* pLast, int* pOther)
{
    for (; pFirst != pLast; ++pFirst, ++pOther)
    {
        int n = *pFirst;
        *pFirst = *pOther;
        *pOther = n;
    }
    return pOther;
}

inline int* Copy(int* pFirst, int* pLast, int* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

template <class T>
inline void Swap(T& a, T& b)
{
    T t = a;
    a = b;
    b = t;
}

// Swaps two vectors: pointers when both are on the heap, otherwise element by element, moving the larger one's
// data to a new heap block when it does not fit in the other's inline buffer.
// 0x00000001406DBAC0
void sub_00000001406DBAC0(IntVector_1406DBAC0* pThis, IntVector_1406DBAC0* pOther)
{
    if (!pThis->IsLocal() && !pOther->IsLocal())
    {
        Swap(pThis->pData, pOther->pData);
        Swap(pThis->nSize, pOther->nSize);
        long long nCapacity = pThis->nCapacity;
        pThis->nCapacity = ((nCapacity ^ pOther->nCapacity) & CAPACITY_MASK) ^ nCapacity;
        pOther->nCapacity = (pOther->nCapacity & LOCAL_FLAG) | (nCapacity & CAPACITY_MASK);
        return;
    }

    IntVector_1406DBAC0* pSmall = pOther;
    IntVector_1406DBAC0* pLarge = pThis;
    if (pOther->nSize > pThis->nSize)
    {
        pSmall = pThis;
        pLarge = pOther;
    }
    if (pThis->nSize <= pOther->Capacity() && pOther->nSize <= pThis->Capacity())
    {
        int* pRest = SwapRanges(pSmall->begin(), pSmall->end(), pLarge->begin());
        Copy(pRest, pLarge->end(), pSmall->end());
    }
    else if (pLarge->IsLocal())
    {
        unsigned long long nSize = pLarge->nSize;
        Allocator_1406DBAC0* pAllocator = sub_0000000140BB4BD0();
        AllocFn_1406DBAC0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        int* pData = (int*)pfnAlloc(pAllocator, nSize * sizeof(int), 0x10);
        Copy(pLarge->begin(), pLarge->end(), pData);
        Copy(pSmall->begin(), pSmall->end(), pLarge->pData);
        if (!pSmall->IsLocal())
        {
            int* pOld = pSmall->pData;
            Allocator_1406DBAC0* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->pfnFree(pFreeAllocator, pOld);
        }
        pSmall->nCapacity &= CAPACITY_MASK;
        pSmall->pData = pData;
        pSmall->nCapacity = pLarge->nSize & CAPACITY_MASK;
    }
    else
    {
        unsigned long long nSize = pSmall->nSize;
        Allocator_1406DBAC0* pAllocator = sub_0000000140BB4BD0();
        AllocFn_1406DBAC0 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        int* pData = (int*)pfnAlloc(pAllocator, nSize * sizeof(int), 0x10);
        Copy(pSmall->begin(), pSmall->end(), pData);
        pSmall->nCapacity &= CAPACITY_MASK;
        pSmall->pData = pLarge->pData;
        pSmall->nCapacity = pLarge->nCapacity & CAPACITY_MASK;
        pLarge->nCapacity &= CAPACITY_MASK;
        pLarge->pData = pData;
        pLarge->nCapacity = pSmall->nSize & CAPACITY_MASK;
    }
    Swap(pThis->nSize, pOther->nSize);
}
