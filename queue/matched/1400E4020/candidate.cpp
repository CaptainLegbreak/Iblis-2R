#include <string.h>

struct IAllocator_1400E4020
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// A growable array of characters through the allocator adapter.
struct Text_1400E4020
{
    IAllocator_1400E4020* pAllocator;       // 0x00
    char* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

inline void Reallocate_1400E4020(Text_1400E4020* pText, unsigned long long nCapacity)
{
    char* pData = (char*)pText->pAllocator->Allocate(nCapacity, 1);
    unsigned long long nCount = pText->nSize;
    if (nCount)
        memcpy(pData, pText->pData, nCount);
    pText->pAllocator->Free(pText->pData);
    pText->pData = pData;
    pText->nCapacity = (unsigned int)nCapacity;
}

// Grows the storage to hold at least nMinCapacity characters, by half again at least and never below 8.
inline void Reserve_1400E4020(Text_1400E4020* pText, unsigned int nMinCapacity)
{
    unsigned int nOld = pText->nCapacity;
    if (nMinCapacity > nOld)
    {
        unsigned int nGrown = nOld + (nOld >> 1);
        unsigned int nMin = 8;
        const unsigned int& nWanted = nMinCapacity > nGrown ? nMinCapacity : nGrown;
        Reallocate_1400E4020(pText, nWanted < nMin ? nMin : nWanted);
    }
}

// Sets the size; new characters aren't initialized.
// 0x00000001400E4020
void sub_00000001400E4020(Text_1400E4020* pText, unsigned int nSize)
{
    if (nSize >= pText->nSize)
        Reserve_1400E4020(pText, nSize);
    for (unsigned int i = pText->nSize; i < nSize; ++i)
    {
        // a character's default constructor does nothing
    }
    pText->nSize = nSize;
}
