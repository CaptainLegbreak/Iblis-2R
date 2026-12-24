extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0
#pragma intrinsic(memcpy)

struct Array_140207D40
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
};

// Erases the range [pFirst, pLast): moves the tail down, shrinks the count and returns pFirst.
// 0x0000000140207D40
int* sub_0000000140207D40(Array_140207D40* pArray, int* pFirst, int* pLast)
{
    if (pFirst == pLast)
        return pLast;
    long long nTail = pArray->pData + pArray->nCount - pLast;
    memcpy(pFirst, pLast, nTail * sizeof(int));
    pArray->nCount = pFirst + nTail - pArray->pData;
    return pFirst;
}
