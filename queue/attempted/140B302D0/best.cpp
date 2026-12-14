extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_140B302D0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Pair_140B302D0
{
    void* a[2];
};

struct Array_140B302D0
{
    IAllocator_140B302D0* pAllocator;   // 0x00
    Pair_140B302D0* pData;              // 0x08
    unsigned int nSize;                 // 0x10
    unsigned int nCapacity;             // 0x14
};

inline const unsigned int& Max_140B302D0(const unsigned int& a, const unsigned int& b)
{
    return a < b ? b : a;
}

inline unsigned int Grow_140B302D0(unsigned int nCapacity, unsigned int nNeeded)
{
    unsigned int nNew = nCapacity + (nCapacity >> 1);
    const unsigned int nMinimum = 8;
    return Max_140B302D0(Max_140B302D0(nNeeded, nNew), nMinimum);
}

inline void Reserve_140B302D0(Array_140B302D0* pArray, unsigned int nCapacity)
{
    Pair_140B302D0* pData = (Pair_140B302D0*)pArray->pAllocator->Allocate((unsigned long long)nCapacity * 16, 1);
    unsigned long long nSize = pArray->nSize;
    if (nSize)
        memcpy(pData, pArray->pData, nSize * 16);
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pData;
    pArray->nCapacity = nCapacity;
}

// Grows the pointer array's storage to hold at least nNeeded entries (by half again, at least 8), moving the
// existing entries over.
// 0x0000000140B302D0
void sub_0000000140B302D0(Array_140B302D0* pArray, unsigned int nNeeded)
{
    unsigned int nCapacity = pArray->nCapacity;
    if (nNeeded > nCapacity)
        Reserve_140B302D0(pArray, Grow_140B302D0(nCapacity, nNeeded));
}
