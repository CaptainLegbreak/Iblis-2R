// iblis: std:c++17
// Appends a locked copy of a shared pointer to a vector of shared pointers, growing the storage by half
// first when it is full. A value that lives inside the vector itself is found again by its index after the
// storage moves.

extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
#pragma intrinsic(_InterlockedCompareExchange)

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_14084BB80
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct RefCount_140548190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_140548190
{
    void* pObject;                          // 0x00
    RefCount_140548190* pRep;               // 0x08
};
void sub_0000000140548190(SharedPtr_140548190* pFirst, SharedPtr_140548190* pLast);   // 0x0000000140548190

struct Vector_14084BB80
{
    SharedPtr_140548190* pData;                 // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

static inline bool IncrefNz(RefCount_140548190* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        const long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

static inline void CopyLocked(SharedPtr_140548190* pDest, const SharedPtr_140548190* pSource)
{
    pDest->pObject = pSource->pObject;
    pDest->pRep = pSource->pRep;
    if (pDest->pRep && !IncrefNz(pDest->pRep))
        pDest->pObject = nullptr;
}

static inline void Reserve(Vector_14084BB80* pVector, unsigned long long nRequired)
{
    if (nRequired > pVector->nCapacity)
    {
        unsigned long long nCapacity = (pVector->nCapacity >> 1) + pVector->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pVector->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        SharedPtr_140548190* pData = (SharedPtr_140548190*)reinterpret_cast<Allocator_14084BB80*>(pAllocator)->Alloc(nCapacity * sizeof(SharedPtr_140548190), 0x10);
        SharedPtr_140548190* pDest = pData;
        SharedPtr_140548190* pLast = pVector->pData + pVector->nSize;
        for (SharedPtr_140548190* pSource = pVector->pData; pSource != pLast; ++pSource, ++pDest)
        {
            pDest->pObject = pSource->pObject;
            pDest->pRep = pSource->pRep;
            pSource->pObject = nullptr;
            pSource->pRep = nullptr;
        }
        sub_0000000140548190(pVector->pData, pVector->pData + pVector->nSize);
        if (!pVector->bNotOwned)
        {
            SharedPtr_140548190* pOld = pVector->pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pVector->bNotOwned = 0;
        pVector->pData = pData;
    }
}

// 0x000000014084BB80
void sub_000000014084BB80(Vector_14084BB80* pVector, const SharedPtr_140548190* pValue)
{
    unsigned long long nIndex = pValue - pVector->pData;
    if (pVector->nSize == pVector->nCapacity)
        Reserve(pVector, pVector->nCapacity + 1);
    SharedPtr_140548190* pDest = pVector->pData + pVector->nSize;
    if (nIndex < pVector->nSize)
        CopyLocked(pDest, &pVector->pData[nIndex]);
    else
        CopyLocked(pDest, pValue);
    ++pVector->nSize;
}
