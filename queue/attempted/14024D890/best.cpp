void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct ByteRange_140104BA0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned long long nUnknown10;   // 0x10
};

struct ByteVector_140104BA0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};

ByteRange_140104BA0* sub_0000000140105660(ByteVector_140104BA0* pVector, ByteRange_140104BA0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x0000000140105660

// Inserts the bytes [pFirst, pLast) before pWhere: opens a gap, copies both parts with memcpy, and returns the position of the first inserted byte.
// 0x000000014024D890
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_140104BA0 tGap;
    ByteRange_140104BA0* pGap = sub_0000000140105660(pVector, &tGap, pWhere, pLast - pFirst);
    const unsigned char* pSrc = pFirst;
    unsigned long long nSize = pGap->pEnd - pGap->pBegin;
    if (nSize)
    {
        memcpy(pGap->pBegin, pSrc, nSize);
        pSrc += nSize;
    }
    memcpy(pGap->pEnd, pSrc, pLast - pSrc);
    return pVector->pBegin + nOffset;
}
