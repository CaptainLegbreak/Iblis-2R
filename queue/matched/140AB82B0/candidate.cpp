// Storage the array takes its memory from.
struct Allocator_140AB4280
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140AB4280
{
    char aData[0x80];
};

void sub_0000000140AB4280(Entry_140AB4280* pEntries, unsigned int nCount);   // 0x0000000140AB4280

Entry_140AB4280* sub_0000000140AB83B0(Entry_140AB4280* pThis, Entry_140AB4280* pOther);   // 0x0000000140AB83B0

struct Array_140AB82B0
{
    Allocator_140AB4280* pAllocator;    // 0x00
    Entry_140AB4280* pData;             // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};

static __forceinline const unsigned int& MaxLess_140AB82B0(const unsigned int& a, const unsigned int& b) { return a < b ? b : a; }
static __forceinline const unsigned int& MaxGreater_140AB82B0(const unsigned int& a, const unsigned int& b) { return a > b ? a : b; }

// Move-constructs nCount entries at pTo (the entry's move constructor returns the entry) and returns the first.
static __forceinline Entry_140AB4280* MoveAll_140AB82B0(Entry_140AB4280* pTo, Entry_140AB4280* pFrom, unsigned long long nCount)
{
    if (nCount == 0)
        return pTo;
    Entry_140AB4280* pEnd = pTo + nCount;
    Entry_140AB4280* pFirst = sub_0000000140AB83B0(pTo, pFrom);
    for (++pFrom, ++pTo; pTo < pEnd; ++pFrom, ++pTo)
        sub_0000000140AB83B0(pTo, pFrom);
    return pFirst;
}

static __forceinline void Reallocate_140AB82B0(Array_140AB82B0* pArray, unsigned long long nNew)
{
    Entry_140AB4280* pNew = static_cast<Entry_140AB4280*>(pArray->pAllocator->Alloc(nNew * sizeof(Entry_140AB4280), 8));
    pNew = MoveAll_140AB82B0(pNew, pArray->pData, pArray->nSize);
    sub_0000000140AB4280(pArray->pData, pArray->nSize);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pNew;
    pArray->nCapacity = (unsigned int)nNew;
}

// Makes room for at least nCapacity entries: grows by half, to 8 at the least.
// 0x0000000140AB82B0
void sub_0000000140AB82B0(Array_140AB82B0* pArray, unsigned int nCapacity)
{
    if (nCapacity <= pArray->nCapacity)
        return;
    unsigned int nHalf = pArray->nCapacity + pArray->nCapacity / 2;
    unsigned int nGrow = MaxGreater_140AB82B0(nCapacity, nHalf);
    unsigned int nNew = MaxLess_140AB82B0(nGrow, 8u);
    Reallocate_140AB82B0(pArray, nNew);
}
