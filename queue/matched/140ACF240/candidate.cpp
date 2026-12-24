// 0x0000000140ACF240  grows an allocator-backed array of 0x30-byte entries by half, to 8 at least
// Storage the array takes its memory from.
struct Allocator_140ACF240
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140ACF240
{
    char aData[0x30];
};

void sub_0000000140ACF3F0(Entry_140ACF240* pEntries, unsigned int nCount);   // 0x0000000140ACF3F0
// iblis: differs this unit's own view of the types; same registers and sizes

Entry_140ACF240* sub_0000000140ACF6B0(Entry_140ACF240* pThis, Entry_140ACF240* pOther);   // 0x0000000140ACF6B0

struct Array_140ACF240
{
    Allocator_140ACF240* pAllocator;    // 0x00
    Entry_140ACF240* pData;             // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};

static __forceinline const unsigned int& MaxLess_140ACF240(const unsigned int& a, const unsigned int& b) { return a < b ? b : a; }
static __forceinline const unsigned int& MaxGreater_140ACF240(const unsigned int& a, const unsigned int& b) { return a > b ? a : b; }

// Move-constructs nCount entries at pTo (the entry's move constructor returns the entry) and returns the first.
static __forceinline Entry_140ACF240* MoveAll_140ACF240(Entry_140ACF240* pTo, Entry_140ACF240* pFrom, unsigned long long nCount)
{
    if (nCount == 0)
        return pTo;
    Entry_140ACF240* pEnd = pTo + nCount;
    Entry_140ACF240* pFirst = sub_0000000140ACF6B0(pTo, pFrom);
    for (++pFrom, ++pTo; pTo < pEnd; ++pFrom, ++pTo)
        sub_0000000140ACF6B0(pTo, pFrom);
    return pFirst;
}

static __forceinline void Reallocate_140ACF240(Array_140ACF240* pArray, unsigned long long nNew)
{
    Entry_140ACF240* pNew = static_cast<Entry_140ACF240*>(pArray->pAllocator->Alloc(nNew * sizeof(Entry_140ACF240), 8));
    pNew = MoveAll_140ACF240(pNew, pArray->pData, pArray->nSize);
    sub_0000000140ACF3F0(pArray->pData, pArray->nSize);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pNew;
    pArray->nCapacity = (unsigned int)nNew;
}

// Makes room for at least nCapacity entries: grows by half, to 8 at the least.
// 0x0000000140ACF240
void sub_0000000140ACF240(Array_140ACF240* pArray, unsigned int nCapacity)
{
    if (nCapacity <= pArray->nCapacity)
        return;
    unsigned int nHalf = pArray->nCapacity + pArray->nCapacity / 2;
    unsigned int nGrow = MaxGreater_140ACF240(nCapacity, nHalf);
    unsigned int nNew = MaxLess_140ACF240(nGrow, 8u);
    Reallocate_140ACF240(pArray, nNew);
}
