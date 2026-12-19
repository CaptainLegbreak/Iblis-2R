// Grows an array of shared pointers by half (at least to the requested size), moving the pointers into the new
// storage and freeing the old storage when the array owned it.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_140548190;
struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    RefCount_140548190* pRep;               // 0x08
};
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Array_14057AF90
{
    SharedPtr_140548190* pData;                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014057AF90
void sub_000000014057AF90(Array_14057AF90* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNew < nRequired)
            nNew = nRequired;
        pArray->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        SharedPtr_140548190* pNew = static_cast<SharedPtr_140548190*>(pfnAlloc(pAllocator, nNew * sizeof(SharedPtr_140548190), 16));
        SharedPtr_140548190* pDest = pNew;
        SharedPtr_140548190* pEnd = pArray->pData + pArray->nCount;
        for (SharedPtr_140548190* pSrc = pArray->pData; pSrc != pEnd; ++pSrc, ++pDest)
        {
            pDest->pObject = pSrc->pObject;
            pDest->pRep = pSrc->pRep;
            pSrc->pObject = nullptr;
            pSrc->pRep = nullptr;
        }
        sub_0000000140548190(pArray->pData, pArray->pData + pArray->nCount);
        if (!pArray->bNotOwned)
        {
            SharedPtr_140548190* pOld = pArray->pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pArray->bNotOwned = 0;
        pArray->pData = pNew;
    }
}
