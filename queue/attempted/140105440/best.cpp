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

typedef void* (*AllocFn_140105440)(IAllocator_415AEB00* pThis, unsigned long long nSize, unsigned long long nAlignment);

inline void* MEMORY_Alloc_140105440(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    AllocFn_140105440 pfnAlloc = (*reinterpret_cast<AllocFn_140105440**>(pAllocator))[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

inline void MEMORY_Free_140105440(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

template <typename T>
inline T* MoveForward_140105440(T* pFirst, T* pLast, T* pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
    return pDest;
}

template <typename T>
inline void MoveBackward_140105440(T* pFirst, T* pLast, T* pDestLast)
{
    while (pLast != pFirst)
        *--pDestLast = *--pLast;
}

// The gap opened by an insert: [pBegin, pLiveEnd) still holds old entries, [pLiveEnd, pEnd) is free storage.
struct Gap_140105440
{
    void** pBegin;
    void** pLiveEnd;
    void** pEnd;
};

struct PointerArray_140105440
{
    void** pData;                               // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    Gap_140105440 OpenGap(void** pPos, unsigned long long nCount);
};

// Opens room for nCount entries at pPos, growing the storage by half when it is full, and returns the gap.
// 0x0000000140105440
Gap_140105440 PointerArray_140105440::OpenGap(void** pPos, unsigned long long nCount)
{
    unsigned long long nIndex = pPos - pData;
    unsigned long long nOldSize = nSize;
    unsigned long long nNewSize = nOldSize + nCount;
    nSize = nNewSize;
    Gap_140105440 tGap;
    if (nNewSize <= nCapacity)
    {
        if (nIndex + nCount < nOldSize)
        {
            MoveForward_140105440(pData + (nOldSize - nCount), pData + nOldSize, pData + nOldSize);
            MoveBackward_140105440(pPos, pData + (nOldSize - nCount), pData + nOldSize);
            tGap.pBegin = pPos;
            tGap.pLiveEnd = pPos + nCount;
            tGap.pEnd = pPos + nCount;
        }
        else
        {
            MoveForward_140105440(pPos, pData + nOldSize, pData + (nIndex + nCount));
            tGap.pBegin = pPos;
            tGap.pLiveEnd = pData + nOldSize;
            tGap.pEnd = pData + (nIndex + nCount);
        }
        return tGap;
    }

    unsigned long long nNewCapacity = nCapacity + (nCapacity >> 1);
    if (nNewCapacity < nNewSize)
        nNewCapacity = nNewSize;
    nCapacity = nNewCapacity;
    void** pNew = (void**)MEMORY_Alloc_140105440(nNewCapacity * sizeof(void*));
    void** pGap = MoveForward_140105440(pData, pPos, pNew);
    void** pGapEnd = pGap + nCount;
    MoveForward_140105440(pPos, pData + nOldSize, pGapEnd);
    if (!bNotOwned)
        MEMORY_Free_140105440(pData);
    bNotOwned = 0;
    pData = pNew;
    tGap.pBegin = pGap;
    tGap.pLiveEnd = pGap;
    tGap.pEnd = pGapEnd;
    return tGap;
}
