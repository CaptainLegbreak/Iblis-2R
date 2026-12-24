struct AllocatorObject_1400D6190;
struct AllocatorVtbl_1400D6190
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1400D6190* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1400D6190* pThis, void* pMemory);
};
struct AllocatorObject_1400D6190
{
    AllocatorVtbl_1400D6190* pVtbl;
};
AllocatorObject_1400D6190* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct GrowArray_1400D6190
{
    unsigned int* pData;                           // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};


void sub_00000001400D60E0(GrowArray_1400D6190* pArray, unsigned long long nMinimum);   // 0x00000001400D60E0

// Appends one element; the value is read again from the new storage when it lived in the array that grew.
inline void PushBack_140BAFE40(GrowArray_1400D6190* pArray, const unsigned int& nValue)
{
    long long nIndex = &nValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001400D60E0(pArray, pArray->nCapacity + 1);
    unsigned int* pDest = &pArray->pData[pArray->nCount];
    const unsigned int* pSource = (unsigned long long)nIndex < pArray->nCount ? &pArray->pData[nIndex] : &nValue;
    *pDest = *pSource;
    ++pArray->nCount;
}

struct BackInserter_140BAFE40
{
    GrowArray_1400D6190* pArray;

    explicit BackInserter_140BAFE40(GrowArray_1400D6190& tArray) : pArray(&tArray) {}
};

// std::copy into a back inserter: appends each element of [pFirst, pLast) and returns the inserter.
// 0x0000000140BAFE40
BackInserter_140BAFE40 sub_0000000140BAFE40(const unsigned int* pFirst, const unsigned int* pLast, BackInserter_140BAFE40 tOut)
{
    for (; pFirst != pLast; ++pFirst)
        PushBack_140BAFE40(tOut.pArray, *pFirst);
    return tOut;
}
