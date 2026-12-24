#include <cstring>
#include <new>

// Process allocator: slot 1 allocates (size, alignment), slot 4 frees.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void* (*AllocFn_1402A4270)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);

inline void* MEMORY_Alloc_1402A4270(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_1402A4270 pfnAlloc = (*reinterpret_cast<AllocFn_1402A4270**>(pAllocator))[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

inline void MEMORY_Free_1402A4270(void* pMemory)
{
    sub_0000000140B3AC60()->Free(pMemory);
}

struct Entry_1402A4270
{
    unsigned long long aData[9];
};

struct Array_1402A4270
{
    Entry_1402A4270* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

inline void ARRAY_Erase_1402A4270(Array_1402A4270* pThis, Entry_1402A4270* pFirst, Entry_1402A4270* pLast)
{
    if (pFirst == pLast)
        return;
    unsigned long long nMove = (pThis->pData + pThis->nSize) - pLast;
    memcpy(pFirst, pLast, nMove * sizeof(Entry_1402A4270));
    pThis->nSize = (pFirst + nMove) - pThis->pData;
}

inline void ARRAY_Reserve_1402A4270(Array_1402A4270* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    unsigned long long nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    Entry_1402A4270* pNew = (Entry_1402A4270*)MEMORY_Alloc_1402A4270(nCapacity * sizeof(Entry_1402A4270));
    Entry_1402A4270* pDest = pNew;
    Entry_1402A4270* pEnd = pThis->pData + pThis->nSize;
    for (Entry_1402A4270* p = pThis->pData; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (!pThis->bNotOwned)
        MEMORY_Free_1402A4270(pThis->pData);
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}

// Resizes the array to nSize entries: drops the tail, or grows the storage and zeroes the new entries.
// 0x00000001402A4270
void sub_00000001402A4270(Array_1402A4270* pThis, unsigned long long nSize)
{
    if (nSize < pThis->nSize)
    {
        ARRAY_Erase_1402A4270(pThis, pThis->pData + nSize, pThis->pData + pThis->nSize);
    }
    else if (nSize > pThis->nSize)
    {
        ARRAY_Reserve_1402A4270(pThis, nSize);
        Entry_1402A4270* pEnd = pThis->pData + nSize;
        for (Entry_1402A4270* p = pThis->pData + pThis->nSize; p != pEnd; ++p)
            new (p) Entry_1402A4270();
        pThis->nSize = nSize;
    }
}
