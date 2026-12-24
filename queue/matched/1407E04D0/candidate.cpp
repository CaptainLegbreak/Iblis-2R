extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
#pragma intrinsic(memcpy)

struct Array_1407E04D0
{
    void** pData;                             // 0x00
    unsigned long long nCount;              // 0x08
};

// Erases the range [pFirst, pLast): moves the tail down, shrinks the count and returns pFirst.
// 0x00000001407E04D0
void** sub_00000001407E04D0(Array_1407E04D0* pArray, void** pFirst, void** pLast)
{
    if (pFirst == pLast)
        return pLast;
    long long nTail = pArray->pData + pArray->nCount - pLast;
    memcpy(pFirst, pLast, nTail * sizeof(void*));
    pArray->nCount = pFirst + nTail - pArray->pData;
    return pFirst;
}
