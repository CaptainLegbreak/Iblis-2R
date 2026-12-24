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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1404D9940;
struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    RefCount_1404D9940* pRep;               // 0x08
};
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Array_14050C580
{
    SharedPtr_1404D9940* pData;                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// 0x000000014050C580
void sub_000000014050C580(Array_14050C580* pArray, unsigned long long nRequired)
{
    if (nRequired > pArray->nCapacity)
    {
        unsigned long long nNew = pArray->nCapacity + (pArray->nCapacity >> 1);
        if (nNew < nRequired)
            nNew = nRequired;
        pArray->nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
        SharedPtr_1404D9940* pNew = static_cast<SharedPtr_1404D9940*>(pfnAlloc(pAllocator, nNew * sizeof(SharedPtr_1404D9940), 16));
        SharedPtr_1404D9940* pDest = pNew;
        SharedPtr_1404D9940* pEnd = pArray->pData + pArray->nCount;
        for (SharedPtr_1404D9940* pSrc = pArray->pData; pSrc != pEnd; ++pSrc, ++pDest)
        {
            pDest->pObject = pSrc->pObject;
            pDest->pRep = pSrc->pRep;
            pSrc->pObject = nullptr;
            pSrc->pRep = nullptr;
        }
        sub_00000001404D9940(pArray->pData, pArray->pData + pArray->nCount);
        if (!pArray->bNotOwned)
        {
            SharedPtr_1404D9940* pOld = pArray->pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
        pArray->bNotOwned = 0;
        pArray->pData = pNew;
    }
}
