// iblis: std:c++17
struct AllocatorObject_140649E90;
struct AllocatorVtbl_140649E90
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_140649E90* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_140649E90* pThis, void* pMemory);
};
struct AllocatorObject_140649E90
{
    AllocatorVtbl_140649E90* pVtbl;
};
AllocatorObject_140649E90* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct Pair_140649E90
{
    float fFirst;
    float fSecond;
};

struct Array_140649E90
{
    Pair_140649E90* pData;                         // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacityBits;              // 0x10: capacity, top bit set when the storage is borrowed

    unsigned long long Capacity() const { return nCapacityBits & 0x7FFFFFFFFFFFFFFF; }
    bool IsOwned() const { return (long long)nCapacityBits >= 0; }

    void Assign(const Pair_140649E90* pFirst, const Pair_140649E90* pLast)
    {
        unsigned long long nNewCount = pLast - pFirst;
        if (nNewCount > Capacity() || IsOwned())
        {
            AllocatorObject_140649E90* pAllocator = sub_0000000140BB4BD0();
            void* (*pfnAllocate)(AllocatorObject_140649E90*, unsigned long long, unsigned long long) = pAllocator->pVtbl->pfnAllocate;
            pData = (Pair_140649E90*)pfnAllocate(pAllocator, nNewCount * sizeof(Pair_140649E90), 0x10);
            nCapacityBits = nNewCount & 0x7FFFFFFFFFFFFFFF;
        }
        Pair_140649E90* pDest = pData;
        while (pFirst != pLast)
            *pDest++ = *pFirst++;
        nCount = nNewCount;
    }

    Array_140649E90& operator=(Array_140649E90&& tOther)
    {
        if (this == &tOther)
            return *this;
        if (IsOwned())
        {
            void* pOld = pData;
            AllocatorObject_140649E90* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->pfnFree(pAllocator, pOld);
            pData = nullptr;
        }
        if (tOther.IsOwned())
        {
            nCapacityBits &= 0x7FFFFFFFFFFFFFFF;
            pData = tOther.pData;
            nCount = tOther.nCount;
            nCapacityBits = tOther.nCapacityBits & 0x7FFFFFFFFFFFFFFF;
            tOther.nCapacityBits &= 0x8000000000000000;
            tOther.pData = nullptr;
            tOther.nCount = 0;
            return *this;
        }
        nCount = 0;
        Assign(tOther.pData, tOther.pData + tOther.nCount);
        return *this;
    }
};

struct Record_140649E90
{
    Pair_140649E90 tPair00;                 // 0x00
    int n08;                                // 0x08
    Pair_140649E90 tPair0C;                 // 0x0C
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    short n34;                              // 0x34
    short n36;                              // 0x36
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    Array_140649E90 tPairs;                 // 0x40

    Record_140649E90& sub_0000000140649E90(Record_140649E90&& tOther);
};

// The record's move assignment: copies the plain fields and moves the pair array.
// 0x0000000140649E90
Record_140649E90& Record_140649E90::sub_0000000140649E90(Record_140649E90&& tOther)
{
    tPair00 = tOther.tPair00;
    n08 = tOther.n08;
    tPair0C = tOther.tPair0C;
    n14 = tOther.n14;
    n18 = tOther.n18;
    n1C = tOther.n1C;
    n20 = tOther.n20;
    n24 = tOther.n24;
    n28 = tOther.n28;
    n2C = tOther.n2C;
    n30 = tOther.n30;
    n34 = tOther.n34;
    n36 = tOther.n36;
    n38 = tOther.n38;
    n3C = tOther.n3C;
    tPairs = static_cast<Array_140649E90&&>(tOther.tPairs);
    return *this;
}
