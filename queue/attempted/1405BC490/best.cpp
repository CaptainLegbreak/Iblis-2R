typedef unsigned long long size_t;

struct Allocator_1405BC490;
struct AllocatorVtbl_1405BC490
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_1405BC490* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct Allocator_1405BC490
{
    AllocatorVtbl_1405BC490* pVtbl;
};
Allocator_1405BC490* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Pair_1405BC490
{
    int nKey;                               // 0x00
    struct { unsigned long long a, b; } tValue;   // 0x08
};

struct Vector_1405BC490
{
    Pair_1405BC490* pData;                  // 0x00
    size_t nCount;                          // 0x08
    size_t nCapacityBits;                   // 0x10: capacity, top bit set when the storage belongs to someone else

    static const size_t kCapacityMask = 0x7FFFFFFFFFFFFFFFull;
    size_t Capacity() const { return nCapacityBits & kCapacityMask; }
    bool OwnsStorage() const { return (long long)nCapacityBits >= 0; }

    __forceinline void Steal(Vector_1405BC490& other)
    {
        Pair_1405BC490* pTaken = other.pData;
        nCapacityBits &= kCapacityMask;
        pData = pTaken;
        nCount = other.nCount;
        nCapacityBits = other.nCapacityBits & kCapacityMask;
        other.pData = 0;
        other.nCount = 0;
        other.nCapacityBits &= ~kCapacityMask;
    }

    __forceinline void Assign(const Pair_1405BC490* pFirst, const Pair_1405BC490* pLast)
    {
        size_t nWanted = pLast - pFirst;
        if (nWanted > Capacity() || OwnsStorage())
        {
            Allocator_1405BC490* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(Allocator_1405BC490*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
            pData = (Pair_1405BC490*)pfnAlloc(pAllocator, nWanted * sizeof(Pair_1405BC490), 0x10);
            nCapacityBits = nWanted & kCapacityMask;
        }
        Pair_1405BC490* pTo = pData;
        for (; pFirst != pLast; ++pFirst, ++pTo)
        {
            pTo->nKey = pFirst->nKey;
            pTo->tValue = pFirst->tValue;
        }
        nCount = nWanted;
    }
};

// Move-constructs the vector from pOther: takes its storage when pOther owns it, otherwise copies the 0x18-byte
// entries into storage of its own.
// 0x00000001405BC490
Vector_1405BC490* sub_00000001405BC490(Vector_1405BC490* pThis, Vector_1405BC490* pOther)
{
    pThis->pData = 0;
    pThis->nCount = 0;
    pThis->nCapacityBits = 0;
    if (pOther->OwnsStorage())
        pThis->Steal(*pOther);
    else
        pThis->Assign(pOther->pData, pOther->pData + pOther->nCount);
    return pThis;
}
