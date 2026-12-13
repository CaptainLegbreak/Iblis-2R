extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0
#pragma intrinsic(memcpy)

struct Array_14024D090
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
};

// Erases the range [pFirst, pLast): moves the tail down, shrinks the count and returns pFirst.
// 0x000000014024D090
int* sub_000000014024D090(Array_14024D090* pArray, int* pFirst, int* pLast)
{
    if (pFirst == pLast)
        return pLast;
    long long nTail = pArray->pData + pArray->nCount - pLast;
    memcpy(pFirst, pLast, nTail * sizeof(int));
    pArray->nCount = pFirst + nTail - pArray->pData;
    return pFirst;
}
