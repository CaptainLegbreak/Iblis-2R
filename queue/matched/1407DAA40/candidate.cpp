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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1407DAA40
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

struct RefCount_1404D9940
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct SharedPtr_1404D9940
{
    void* pObject;                          // 0x00
    RefCount_1404D9940* pRep;               // 0x08
};
void sub_00000001404D9940(SharedPtr_1404D9940* pFirst, SharedPtr_1404D9940* pLast);   // 0x00000001404D9940

struct Vector_1407DAA40
{
    SharedPtr_1404D9940* pData;                 // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

static inline bool IncrefNz(RefCount_1404D9940* pRep)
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

static inline void CopyLocked(SharedPtr_1404D9940* pDest, const SharedPtr_1404D9940* pSource)
{
    pDest->pObject = pSource->pObject;
    pDest->pRep = pSource->pRep;
    if (pDest->pRep && !IncrefNz(pDest->pRep))
        pDest->pObject = nullptr;
}

static inline void Reserve(Vector_1407DAA40* pVector, unsigned long long nRequired)
{
    if (nRequired > pVector->nCapacity)
    {
        unsigned long long nCapacity = (pVector->nCapacity >> 1) + pVector->nCapacity;
        if (nCapacity < nRequired)
            nCapacity = nRequired;
        pVector->nCapacity = nCapacity;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        SharedPtr_1404D9940* pData = (SharedPtr_1404D9940*)reinterpret_cast<Allocator_1407DAA40*>(pAllocator)->Alloc(nCapacity * sizeof(SharedPtr_1404D9940), 0x10);
        SharedPtr_1404D9940* pDest = pData;
        SharedPtr_1404D9940* pLast = pVector->pData + pVector->nSize;
        for (SharedPtr_1404D9940* pSource = pVector->pData; pSource != pLast; ++pSource, ++pDest)
        {
            pDest->pObject = pSource->pObject;
            pDest->pRep = pSource->pRep;
            pSource->pObject = nullptr;
            pSource->pRep = nullptr;
        }
        sub_00000001404D9940(pVector->pData, pVector->pData + pVector->nSize);
        if (!pVector->bNotOwned)
        {
            SharedPtr_1404D9940* pOld = pVector->pData;
            IAllocator_415AEB00* pFreeAllocator = sub_0000000140B3AC60();
            pFreeAllocator->pVtbl->Free(pFreeAllocator, pOld);
        }
        pVector->bNotOwned = 0;
        pVector->pData = pData;
    }
}

// 0x00000001407DAA40
void sub_00000001407DAA40(Vector_1407DAA40* pVector, const SharedPtr_1404D9940* pValue)
{
    unsigned long long nIndex = pValue - pVector->pData;
    if (pVector->nSize == pVector->nCapacity)
        Reserve(pVector, pVector->nCapacity + 1);
    SharedPtr_1404D9940* pDest = pVector->pData + pVector->nSize;
    if (nIndex < pVector->nSize)
        CopyLocked(pDest, &pVector->pData[nIndex]);
    else
        CopyLocked(pDest, pValue);
    ++pVector->nSize;
}
