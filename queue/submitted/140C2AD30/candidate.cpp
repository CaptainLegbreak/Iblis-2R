struct AllocatorObject_1400EDA80;
struct AllocatorVtbl_1400EDA80
{
    void* pfnSlot0;
    void* (*pfnAllocate)(AllocatorObject_1400EDA80* pThis, unsigned long long nSize, unsigned long long nAlignment);
    void* pfnSlot2;
    void* pfnSlot3;
    void (*pfnFree)(AllocatorObject_1400EDA80* pThis, void* pMemory);
};
struct AllocatorObject_1400EDA80
{
    AllocatorVtbl_1400EDA80* pVtbl;
};
AllocatorObject_1400EDA80* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator's vtable is spelled out, as in the grow helper's unit

struct GrowArray_1400EDA80
{
    unsigned int* pData;                           // 0x00
    unsigned long long nCount;                     // 0x08
    unsigned long long nCapacity : 63;             // 0x10
    unsigned long long bFlag : 1;
};


void sub_00000001400ED9D0(GrowArray_1400EDA80* pArray, unsigned long long nMinimum);   // 0x00000001400ED9D0

// Appends one element; the value is read again from the new storage when it lived in the array that grew.
inline void PushBack_140C2AD30(GrowArray_1400EDA80* pArray, const unsigned int& nValue)
{
    long long nIndex = &nValue - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001400ED9D0(pArray, pArray->nCapacity + 1);
    unsigned int* pDest = &pArray->pData[pArray->nCount];
    const unsigned int* pSource = (unsigned long long)nIndex < pArray->nCount ? &pArray->pData[nIndex] : &nValue;
    *pDest = *pSource;
    ++pArray->nCount;
}

struct BackInserter_140C2AD30
{
    GrowArray_1400EDA80* pArray;

    explicit BackInserter_140C2AD30(GrowArray_1400EDA80& tArray) : pArray(&tArray) {}
};

// std::copy into a back inserter: appends each element of [pFirst, pLast) and returns the inserter.
// 0x0000000140C2AD30
BackInserter_140C2AD30 sub_0000000140C2AD30(const unsigned int* pFirst, const unsigned int* pLast, BackInserter_140C2AD30 tOut)
{
    for (; pFirst != pLast; ++pFirst)
        PushBack_140C2AD30(tOut.pArray, *pFirst);
    return tOut;
}
