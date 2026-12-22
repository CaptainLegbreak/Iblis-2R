// Storage the array takes its memory from.
struct Allocator_140B2E260
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B2E260
{
    char aData[0x80];
};

void sub_0000000140B2E260(Entry_140B2E260* pEntries, unsigned int nCount);   // 0x0000000140B2E260

Entry_140B2E260* sub_0000000140B32370(Entry_140B2E260* pThis, Entry_140B2E260* pOther);   // 0x0000000140B32370

struct Array_140B32270
{
    Allocator_140B2E260* pAllocator;    // 0x00
    Entry_140B2E260* pData;             // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};

static __forceinline const unsigned int& MaxLess_140B32270(const unsigned int& a, const unsigned int& b) { return a < b ? b : a; }
static __forceinline const unsigned int& MaxGreater_140B32270(const unsigned int& a, const unsigned int& b) { return a > b ? a : b; }

// Move-constructs nCount entries at pTo (the entry's move constructor returns the entry) and returns the first.
static __forceinline Entry_140B2E260* MoveAll_140B32270(Entry_140B2E260* pTo, Entry_140B2E260* pFrom, unsigned long long nCount)
{
    if (nCount == 0)
        return pTo;
    Entry_140B2E260* pEnd = pTo + nCount;
    Entry_140B2E260* pFirst = sub_0000000140B32370(pTo, pFrom);
    for (++pFrom, ++pTo; pTo < pEnd; ++pFrom, ++pTo)
        sub_0000000140B32370(pTo, pFrom);
    return pFirst;
}

static __forceinline void Reallocate_140B32270(Array_140B32270* pArray, unsigned long long nNew)
{
    Entry_140B2E260* pNew = static_cast<Entry_140B2E260*>(pArray->pAllocator->Alloc(nNew * sizeof(Entry_140B2E260), 8));
    pNew = MoveAll_140B32270(pNew, pArray->pData, pArray->nSize);
    sub_0000000140B2E260(pArray->pData, pArray->nSize);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pNew;
    pArray->nCapacity = (unsigned int)nNew;
}

// Makes room for at least nCapacity entries: grows by half, to 8 at the least.
// 0x0000000140B32270
void sub_0000000140B32270(Array_140B32270* pArray, unsigned int nCapacity)
{
    if (nCapacity <= pArray->nCapacity)
        return;
    unsigned int nHalf = pArray->nCapacity + pArray->nCapacity / 2;
    unsigned int nGrow = MaxGreater_140B32270(nCapacity, nHalf);
    unsigned int nNew = MaxLess_140B32270(nGrow, 8u);
    Reallocate_140B32270(pArray, nNew);
}
