extern "C" void* memcpy(void*, const void*, unsigned long long);

struct IAllocator_140AB6310
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_140AB6310
{
    char unk0x00[0x10];
};

struct Array_140AB6310
{
    IAllocator_140AB6310* pAllocator;       // 0x00
    Element_140AB6310* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

inline void Reallocate(Array_140AB6310* pArray, unsigned long long nCapacity)
{
    Element_140AB6310* pData = (Element_140AB6310*)pArray->pAllocator->Allocate(nCapacity * sizeof(Element_140AB6310), 1);
    unsigned long long nCount = pArray->nSize;
    if (nCount)
        memcpy(pData, pArray->pData, nCount * sizeof(Element_140AB6310));
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pData;
    pArray->nCapacity = (unsigned int)nCapacity;
}

// Grows the array's storage to hold at least nMinCapacity elements, by half again at least and never below 8.
// 0x0000000140AB6310
void sub_0000000140AB6310(Array_140AB6310* pArray, unsigned int nMinCapacity)
{
    unsigned int nOld = pArray->nCapacity;
    if (nMinCapacity > nOld)
    {
        unsigned int nGrown = nOld + (nOld >> 1);
        unsigned int nMin = 8;
        const unsigned int& nWanted = nMinCapacity > nGrown ? nMinCapacity : nGrown;
        Reallocate(pArray, nWanted < nMin ? nMin : nWanted);
    }
}
