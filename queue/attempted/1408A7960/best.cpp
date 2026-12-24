typedef unsigned long long size_t;

struct GlobalAllocator_1408A7960
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Pair_1408A7960
{
    int nFirst;
    int nSecond;
};

__forceinline void CopyRange_1408A7960(const Pair_1408A7960* pFirst, const Pair_1408A7960* pLast, Pair_1408A7960* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// A bc vector of 8-byte entries with room for 4 inline.
struct SmallVector_1408A7960
{
    Pair_1408A7960* pData;                  // 0x00
    size_t nCount;                          // 0x08
    size_t nCapacityBits;                   // 0x10: capacity, top bit set when the storage is not owned
    Pair_1408A7960 aInline[4];              // 0x18

    static const size_t kCapacityMask = 0x7FFFFFFFFFFFFFFFull;
    size_t Capacity() const { return nCapacityBits & kCapacityMask; }
    bool OwnsStorage() const { return (long long)nCapacityBits >= 0; }

    __forceinline void Steal(SmallVector_1408A7960& other)
    {
        Pair_1408A7960* pTaken = other.pData;
        nCapacityBits &= kCapacityMask;
        pData = pTaken;
        nCount = other.nCount;
        nCapacityBits = other.nCapacityBits & kCapacityMask;
        other.nCapacityBits &= ~kCapacityMask;
        other.pData = 0;
        other.nCount = 0;
    }

    __forceinline void Assign(const Pair_1408A7960* pFirst, const Pair_1408A7960* pLast)
    {
        size_t nWanted = pLast - pFirst;
        if (nWanted > Capacity() || OwnsStorage())
        {
            size_t nBytes = nWanted * sizeof(Pair_1408A7960);
            Pair_1408A7960* pNew;
            if (nBytes == 0)
                pNew = 0;
            else
                pNew = (Pair_1408A7960*)reinterpret_cast<GlobalAllocator_1408A7960*>(&g_0000000141C1DCD0)->Allocate(nBytes, 4);
            pData = pNew;
            nCapacityBits = nWanted & kCapacityMask;
        }
        CopyRange_1408A7960(pFirst, pLast, pData);
        nCount = nWanted;
    }
};

// Move-constructs the small vector: starts on its inline buffer, then takes pOther's storage when pOther owns it, or
// copies pOther's entries (into the inline buffer when they fit).
// 0x00000001408A7960
SmallVector_1408A7960* sub_00000001408A7960(SmallVector_1408A7960* pThis, SmallVector_1408A7960* pOther)
{
    pThis->nCount = 0;
    pThis->pData = pThis->aInline;
    pThis->nCapacityBits = 0x8000000000000004ull;
    if (pOther->OwnsStorage())
        pThis->Steal(*pOther);
    else
        pThis->Assign(pOther->pData, pOther->pData + pOther->nCount);
    return pThis;
}
