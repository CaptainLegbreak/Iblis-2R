extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_140B1BA90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Array_140B1BA90
{
    IAllocator_140B1BA90* pAllocator;   // 0x00
    void** pData;                       // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};

inline const unsigned int& Max_140B1BA90(const unsigned int& a, const unsigned int& b)
{
    return a < b ? b : a;
}

inline unsigned int Grow_140B1BA90(unsigned int nCapacity, unsigned int nNeeded)
{
    unsigned int nNew = nCapacity + (nCapacity >> 1);
    const unsigned int nMinimum = 8;
    return Max_140B1BA90(Max_140B1BA90(nNeeded, nNew), nMinimum);
}

inline void Reserve_140B1BA90(Array_140B1BA90* pArray, unsigned int nCapacity)
{
    void** pData = (void**)pArray->pAllocator->Allocate((unsigned long long)nCapacity * 8, 8);
    unsigned long long nSize = pArray->nSize;
    if (nSize)
        memcpy(pData, pArray->pData, nSize * 8);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pData;
    pArray->nCapacity = nCapacity;
}

// Grows the pointer array's storage to hold at least nNeeded entries (by half again, at least 8), moving the
// existing entries over.
// 0x0000000140B1BA90
void sub_0000000140B1BA90(Array_140B1BA90* pArray, unsigned int nNeeded)
{
    unsigned int nCapacity = pArray->nCapacity;
    if (nNeeded > nCapacity)
        Reserve_140B1BA90(pArray, Grow_140B1BA90(nCapacity, nNeeded));
}
