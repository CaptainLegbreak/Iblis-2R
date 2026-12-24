#include <string.h>
#include <new>

struct IAllocator_140B5FCA0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct Entry_140B5FCA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// A growable array of entries through the allocator adapter.
struct Array_140B5FCA0
{
    IAllocator_140B5FCA0* pAllocator;       // 0x00
    Entry_140B5FCA0* pData;                 // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14
};

inline void Reallocate_140B5FCA0(Array_140B5FCA0* pText, unsigned long long nCapacity)
{
    Entry_140B5FCA0* pData = (Entry_140B5FCA0*)pText->pAllocator->Allocate(nCapacity * sizeof(Entry_140B5FCA0), 8);
    unsigned long long nCount = pText->nSize;
    if (nCount)
        memcpy(pData, pText->pData, nCount * sizeof(Entry_140B5FCA0));
    pText->pAllocator->Free(pText->pData);
    pText->pData = pData;
    pText->nCapacity = (unsigned int)nCapacity;
}

// Grows the storage to hold at least nMinCapacity entries, by half again at least and never below 8.
inline void Reserve_140B5FCA0(Array_140B5FCA0* pText, unsigned int nMinCapacity)
{
    unsigned int nOld = pText->nCapacity;
    if (nMinCapacity > nOld)
    {
        unsigned int nGrown = nOld + (nOld >> 1);
        unsigned int nMin = 8;
        const unsigned int& nWanted = nMinCapacity > nGrown ? nMinCapacity : nGrown;
        Reallocate_140B5FCA0(pText, nWanted < nMin ? nMin : nWanted);
    }
}

// Sets the size; new entries are empty.
// 0x0000000140B5FCA0
void sub_0000000140B5FCA0(Array_140B5FCA0* pText, unsigned int nSize)
{
    if (nSize >= pText->nSize)
    {
        Reserve_140B5FCA0(pText, nSize);
        for (unsigned int i = pText->nSize; i < nSize; ++i)
            new (&pText->pData[i]) Entry_140B5FCA0();
    }
    pText->nSize = nSize;
}
