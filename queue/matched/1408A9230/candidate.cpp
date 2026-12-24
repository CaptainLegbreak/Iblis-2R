typedef unsigned long long size_t;

struct GlobalAllocator_1408A9230
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct PtrVector_1408A9230
{
    void** pData;                           // 0x00
    size_t nCount;                          // 0x08
    size_t nCapacity : 63;                  // 0x10
    size_t bNotOwned : 1;                   //       the storage belongs to someone else
};

__forceinline void CopyRange_1408A9230(void* const* pFirst, void* const* pLast, void** pDest)
{
    for (; pFirst != pLast; ++pFirst, ++pDest)
        *pDest = *pFirst;
}

// Reserves room for at least nWanted pointers: grows by half (or to nWanted), copies the pointers over and frees the
// old storage when it was owned.
// 0x00000001408A9230
void sub_00000001408A9230(PtrVector_1408A9230* pVector, size_t nWanted)
{
    if (nWanted <= pVector->nCapacity)
        return;
    size_t nNew = pVector->nCapacity / 2 + pVector->nCapacity;
    if (nNew < nWanted)
        nNew = nWanted;
    pVector->nCapacity = nNew;
    GlobalAllocator_1408A9230* pAllocator = reinterpret_cast<GlobalAllocator_1408A9230*>(&g_0000000141C1DCD0);
    size_t nBytes = nNew * sizeof(void*);
    void** pNew;
    if (nBytes == 0)
        pNew = 0;
    else
        pNew = (void**)pAllocator->Allocate(nBytes, 8);
    CopyRange_1408A9230(pVector->pData, pVector->pData + pVector->nCount, pNew);
    if (!pVector->bNotOwned && pVector->pData)
        pAllocator->Free(pVector->pData);
    pVector->bNotOwned = 0;
    pVector->pData = pNew;
}
