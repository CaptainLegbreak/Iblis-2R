// Grows the array of 24-byte entries to hold at least nMinimum: capacity grows by half (at least to nMinimum and 8),
// the old entries are copied over and the old storage is freed through the array's allocator.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct IAllocator_140B2EF20
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B2EF20
{
    unsigned char a[0x18];
};

struct Array_140B2EF20
{
    IAllocator_140B2EF20* pAllocator;   // 0x00
    Entry_140B2EF20* pData;             // 0x08
    unsigned int nCount;                // 0x10
    unsigned int nCapacity;             // 0x14
};

inline unsigned int Max_140B2EF20(unsigned int a, unsigned int b) { return a < b ? b : a; }

// 0x0000000140B2EF20
void sub_0000000140B2EF20(Array_140B2EF20* pArray, unsigned int nMinimum)
{
    unsigned int nCapacity = pArray->nCapacity;
    if (nMinimum > nCapacity)
    {
        unsigned int nNew = Max_140B2EF20(8u, Max_140B2EF20(nMinimum, nCapacity + (nCapacity >> 1)));
        Entry_140B2EF20* pNew = (Entry_140B2EF20*)pArray->pAllocator->Allocate(nNew * sizeof(Entry_140B2EF20), 8);
        unsigned long long nCount = pArray->nCount;
        if (nCount)
            memcpy(pNew, pArray->pData, nCount * sizeof(Entry_140B2EF20));
        pArray->pAllocator->Free(pArray->pData);
        pArray->pData = pNew;
        pArray->nCapacity = nNew;
    }
}
