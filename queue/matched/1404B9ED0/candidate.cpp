// Inserts a range of ints at a position of a growable array and returns the position of the first one.
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

// The two free spans that an insert opened.
struct Gap_140210350
{
    int* pFirst;                            // 0x00
    int* pSecond;                           // 0x08
    int* p10;                               // 0x10
    int* p18;                               // 0x18
};
struct IntArray_14020B9D0
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08

    // non-original: noalias, link-time code generation knew what this callee does with the memory it is given
    __declspec(noalias) Gap_140210350 Insert(int* pPosition, unsigned long long n);   // 0x0000000140210350

    int* InsertRange(int* pPosition, const int* pBegin, const int* pEnd);
};

static inline int* Copy_1404B9ED0(const int* pFirst, const int* pLast, int* pDest)
{
    memcpy(pDest, pFirst, (pLast - pFirst) * sizeof(int));
    return pDest + (pLast - pFirst);
}

// 0x00000001404B9ED0
int* IntArray_14020B9D0::InsertRange(int* pPosition, const int* pBegin, const int* pEnd)
{
    long long nIndex = pPosition - pData;
    Gap_140210350 tSpans = Insert(pPosition, pEnd - pBegin);
    unsigned long long nFirst = tSpans.pSecond - tSpans.pFirst;
    if (nFirst)
    {
        Copy_1404B9ED0(pBegin, pBegin + nFirst, tSpans.pFirst);
        pBegin += nFirst;
    }
    Copy_1404B9ED0(pBegin, pEnd, tSpans.pSecond);
    return pData + nIndex;
}
