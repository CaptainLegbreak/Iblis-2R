// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

typedef unsigned long long U64;

// A pointer array with a tagged capacity: the top bit set means the storage is not owned.
struct PtrArray_1409878A0
{
    void** pData;                           // 0x00
    U64 nSize;                              // 0x08
    long long nRawCapacity;                 // 0x10

    U64 Capacity() const { return (U64)nRawCapacity & 0x7FFFFFFFFFFFFFFFull; }

    void Reserve(U64 nRequired)
    {
        if (nRequired > Capacity())
        {
            U64 nCapacity = (Capacity() >> 1) + Capacity();
            if (nCapacity < nRequired)
                nCapacity = nRequired;
            U64 nOldTag = (U64)nRawCapacity;
            nRawCapacity = (long long)(nOldTag ^ ((nOldTag ^ nCapacity) & 0x7FFFFFFFFFFFFFFFull));
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void** pNew = (void**)pAllocator->Alloc(nCapacity * 8, 16);
            void** pOut = pNew;
            for (void** pOld = pData, **pEnd = pData + nSize; pOld != pEnd; ++pOld, ++pOut)
                *pOut = *pOld;
            if (nRawCapacity >= 0)
            {
                void** pOld = pData;
                IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
                pFreeAllocator->Free(pOld);
            }
            nRawCapacity &= 0x7FFFFFFFFFFFFFFFll;
            pData = pNew;
        }
    }

    void PushBack(void* const& pValue)
    {
        U64 nIndex = &pValue - pData;
        if (nSize == Capacity())
            Reserve(Capacity() + 1);
        void* const* pSource = &pValue;
        if (nIndex < nSize)
            pSource = &pData[nIndex];
        pData[nSize] = *pSource;
        ++nSize;
    }
};

struct BackInserter_1409878A0
{
    PtrArray_1409878A0* pArray;
};

// Appends a pointer through a back inserter (safe when the value lives in the array itself).
// 0x00000001409878A0
BackInserter_1409878A0* sub_00000001409878A0(BackInserter_1409878A0* pThis, void* const& pValue)
{
    PtrArray_1409878A0* pArray = pThis->pArray;
    U64 nIndex = &pValue - pArray->pData;
    if (pArray->nSize == pArray->Capacity())
    {
        U64 nRequired = pArray->Capacity() + 1;
        if (nRequired > pArray->Capacity())
        {
            U64 nCapacity = (pArray->Capacity() >> 1) + pArray->Capacity();
            if (nCapacity < nRequired)
                nCapacity = nRequired;
            U64 nOldTag = (U64)pArray->nRawCapacity;
            pArray->nRawCapacity = (long long)(nOldTag ^ ((nOldTag ^ nCapacity) & 0x7FFFFFFFFFFFFFFFull));
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            void** pNew = (void**)pAllocator->Alloc(nCapacity * 8, 16);
            void** pOut = pNew;
            for (void** pOld = pArray->pData, **pEnd = pArray->pData + pArray->nSize; pOld != pEnd; ++pOld, ++pOut)
                *pOut = *pOld;
            if (pArray->nRawCapacity >= 0)
            {
                void** pOld = pArray->pData;
                IAllocator_415AEB00* pFreeAllocator = sub_0000000140BB4BD0();
                pFreeAllocator->Free(pOld);
            }
            pArray->nRawCapacity &= 0x7FFFFFFFFFFFFFFFll;
            pArray->pData = pNew;
        }
    }
    void** pEnd = pArray->pData + pArray->nSize;
    void* const* pSource = nIndex < pArray->nSize ? &pArray->pData[nIndex] : &pValue;
    *pEnd = *pSource;
    ++pArray->nSize;
    return pThis;
}
