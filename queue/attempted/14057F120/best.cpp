typedef unsigned long long size_t;

struct Allocator_14057F120;
struct AllocatorVtbl_14057F120
{
    void* pfnSlot0;
    void* (*pfnAlloc)(Allocator_14057F120* pThis, unsigned long long nSize, unsigned long long nAlign);   // 0x08
};
struct Allocator_14057F120
{
    AllocatorVtbl_14057F120* pVtbl;
};
Allocator_14057F120* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's slot is read into a register before the call, which a C++ virtual call does not give

struct Pair_14057F120
{
    void* pFirst;
    void* pSecond;
};

struct Vector_14057F120
{
    Pair_14057F120* pData;                  // 0x00
    size_t nCount;                          // 0x08
    size_t nCapacityBits;                   // 0x10: capacity, top bit set when the storage belongs to someone else

    static const size_t kCapacityMask = 0x7FFFFFFFFFFFFFFFull;
    size_t Capacity() const { return nCapacityBits & kCapacityMask; }
    bool OwnsStorage() const { return (long long)nCapacityBits >= 0; }

    __forceinline void Steal(Vector_14057F120& other)
    {
        Pair_14057F120* pTaken = other.pData;
        nCapacityBits &= kCapacityMask;
        pData = pTaken;
        nCount = other.nCount;
        nCapacityBits = other.nCapacityBits & kCapacityMask;
        other.pData = 0;
        other.nCount = 0;
        other.nCapacityBits &= ~kCapacityMask;
    }

    __forceinline void Assign(const Pair_14057F120* pFirst, const Pair_14057F120* pLast)
    {
        size_t nWanted = pLast - pFirst;
        if (nWanted > Capacity() || OwnsStorage())
        {
            Allocator_14057F120* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAlloc)(Allocator_14057F120*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAlloc;
            pData = (Pair_14057F120*)pfnAlloc(pAllocator, nWanted * sizeof(Pair_14057F120), 0x10);
            nCapacityBits = nWanted & kCapacityMask;
        }
        Pair_14057F120* pTo = pData;
        for (; pFirst != pLast; ++pFirst, ++pTo)
            *pTo = *pFirst;
        nCount = nWanted;
    }
};

// Move-constructs the vector from pOther: takes its storage when pOther owns it, otherwise copies the 16-byte
// entries into storage of its own.
// 0x000000014057F120
void sub_000000014057F120(Vector_14057F120* pThis, Vector_14057F120* pOther)
{
    if (pOther->OwnsStorage())
    {
        pThis->Steal(*pOther);
        return;
    }
    pThis->nCount = 0;
    pThis->Assign(pOther->pData, pOther->pData + pOther->nCount);
}
