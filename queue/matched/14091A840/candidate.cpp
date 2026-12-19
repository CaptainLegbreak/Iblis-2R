typedef unsigned long long size_t;

struct GlobalAllocator_14091A840
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct PtrVector_14091A840
{
    void** pData;                           // 0x00
    size_t nCount;                          // 0x08
    size_t nCapacity : 63;                  // 0x10
    size_t bNotOwned : 1;                   //       the storage belongs to someone else
};

__forceinline void CopyRange_14091A840(void* const* pFirst, void* const* pLast, void** pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// Reserves room for at least nWanted pointers: grows by half (or to nWanted), copies the pointers over and frees the
// old storage when it was owned.
// 0x000000014091A840
void sub_000000014091A840(PtrVector_14091A840* pVector, size_t nWanted)
{
    if (nWanted <= pVector->nCapacity)
        return;
    size_t nNew = pVector->nCapacity / 2 + pVector->nCapacity;
    if (nNew < nWanted)
        nNew = nWanted;
    pVector->nCapacity = nNew;
    GlobalAllocator_14091A840* pAllocator = reinterpret_cast<GlobalAllocator_14091A840*>(&g_0000000141D0CEA0);
    size_t nBytes = nNew * sizeof(void*);
    void** pNew;
    if (nBytes == 0)
        pNew = 0;
    else
        pNew = (void**)pAllocator->Allocate(nBytes, 8);
    CopyRange_14091A840(pVector->pData, pVector->pData + pVector->nCount, pNew);
    if (!pVector->bNotOwned && pVector->pData)
        pAllocator->Free(pVector->pData);
    pVector->bNotOwned = 0;
    pVector->pData = pNew;
}
