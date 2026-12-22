// 0x0000000140B48F70  grows an allocator-backed array of 0xA8-byte entries by half, to 8 at least
// Storage the array takes its memory from.
struct Allocator_140B48F70
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B48F70
{
    char aData[0xA8];
};

void sub_0000000140B492A0(Entry_140B48F70* pEntries, unsigned int nCount);   // 0x0000000140B492A0

Entry_140B48F70* sub_0000000140B494E0(Entry_140B48F70* pThis, Entry_140B48F70* pOther);   // 0x0000000140B494E0

struct Array_140B48F70
{
    Allocator_140B48F70* pAllocator;    // 0x00
    Entry_140B48F70* pData;             // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};

static __forceinline const unsigned int& MaxLess_140B48F70(const unsigned int& a, const unsigned int& b) { return a < b ? b : a; }
static __forceinline const unsigned int& MaxGreater_140B48F70(const unsigned int& a, const unsigned int& b) { return a > b ? a : b; }

// Move-constructs nCount entries at pTo (the entry's move constructor returns the entry) and returns the first.
static __forceinline Entry_140B48F70* MoveAll_140B48F70(Entry_140B48F70* pTo, Entry_140B48F70* pFrom, unsigned long long nCount)
{
    if (nCount == 0)
        return pTo;
    Entry_140B48F70* pEnd = pTo + nCount;
    Entry_140B48F70* pFirst = sub_0000000140B494E0(pTo, pFrom);
    for (++pFrom, ++pTo; pTo < pEnd; ++pFrom, ++pTo)
        sub_0000000140B494E0(pTo, pFrom);
    return pFirst;
}

static __forceinline void Reallocate_140B48F70(Array_140B48F70* pArray, unsigned long long nNew)
{
    Entry_140B48F70* pNew = static_cast<Entry_140B48F70*>(pArray->pAllocator->Alloc(nNew * sizeof(Entry_140B48F70), 8));
    pNew = MoveAll_140B48F70(pNew, pArray->pData, pArray->nSize);
    sub_0000000140B492A0(pArray->pData, pArray->nSize);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pNew;
    pArray->nCapacity = (unsigned int)nNew;
}

// Makes room for at least nCapacity entries: grows by half, to 8 at the least.
// 0x0000000140B48F70
void sub_0000000140B48F70(Array_140B48F70* pArray, unsigned int nCapacity)
{
    if (nCapacity <= pArray->nCapacity)
        return;
    unsigned int nHalf = pArray->nCapacity + pArray->nCapacity / 2;
    unsigned int nGrow = MaxGreater_140B48F70(nCapacity, nHalf);
    unsigned int nNew = MaxLess_140B48F70(nGrow, 8u);
    Reallocate_140B48F70(pArray, nNew);
}
