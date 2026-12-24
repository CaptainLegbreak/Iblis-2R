
#include <cstring>

struct IAllocator_1400CCB80
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Element_1400CCB80
{
    char unk0x00[0x01];
};

struct Array_1400CCB80
{
    IAllocator_1400CCB80* pAllocator;       // 0x00
    Element_1400CCB80* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

inline void Reallocate(Array_1400CCB80* pArray, unsigned long long nCapacity)
{
    Element_1400CCB80* pData = (Element_1400CCB80*)pArray->pAllocator->Allocate(nCapacity * sizeof(Element_1400CCB80), 1);
    unsigned long long nCount = pArray->nSize;
    if (nCount)
        memcpy(pData, pArray->pData, nCount * sizeof(Element_1400CCB80));
    pArray->pAllocator->Free(pArray->pData);
    pArray->pData = pData;
    pArray->nCapacity = (unsigned int)nCapacity;
}

// Grows the array's storage to hold at least nMinCapacity elements, by half again at least and never below 8.
// 0x00000001400CCB80
void sub_00000001400CCB80(Array_1400CCB80* pArray, unsigned int nMinCapacity)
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
