// Process allocator: slot 1 allocates (size, alignment), slot 4 frees.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

typedef void* (*AllocFn_14057BEF0)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);

// The allocation slot is read into a register before the call, which a plain virtual call does not give.
inline void* MEMORY_Alloc_14057BEF0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_14057BEF0 pfnAlloc = (*reinterpret_cast<AllocFn_14057BEF0**>(pAllocator))[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

inline void MEMORY_Free_14057BEF0(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Entry_14057BEF0
{
    unsigned long long aData[16];
};

struct Array_14057BEF0
{
    Entry_14057BEF0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// Grows the capacity by half (at least to nRequired) and allocates the new storage.
inline Entry_14057BEF0* ARRAY_Grow_14057BEF0(Array_14057BEF0* pThis, unsigned long long nRequired)
{
    unsigned long long nCapacity = pThis->nCapacity + (pThis->nCapacity >> 1);
    if (nCapacity < nRequired)
        nCapacity = nRequired;
    pThis->nCapacity = nCapacity;
    return (Entry_14057BEF0*)MEMORY_Alloc_14057BEF0(nCapacity * sizeof(Entry_14057BEF0));
}

// Makes room for nRequired entries: moves them into new storage, frees the old storage when it was ours, and marks
// the new storage as ours.
// 0x000000014057BEF0
void sub_000000014057BEF0(Array_14057BEF0* pThis, unsigned long long nRequired)
{
    if (nRequired <= pThis->nCapacity)
        return;
    Entry_14057BEF0* pNew = ARRAY_Grow_14057BEF0(pThis, nRequired);
    Entry_14057BEF0* pDest = pNew;
    Entry_14057BEF0* pEnd = pThis->pData + pThis->nSize;
    for (Entry_14057BEF0* p = pThis->pData; p != pEnd; ++p, ++pDest)
        *pDest = *p;
    if (!pThis->bNotOwned)
        MEMORY_Free_14057BEF0(pThis->pData);
    pThis->pData = pNew;
    pThis->bNotOwned = 0;
}
