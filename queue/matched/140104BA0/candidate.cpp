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

// Inserts the bytes [pFirst, pLast) before pWhere: opens a gap, copies the first part with memcpy and the rest byte by
// byte, and returns the position of the first inserted byte.
// 0x0000000140104BA0
unsigned char* sub_0000000140104BA0(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_140104BA0 tGap;
    sub_0000000140105660(pVector, &tGap, pWhere, pLast - pFirst);
    unsigned char* pMid = tGap.pEnd;
    unsigned long long nSize = pMid - tGap.pBegin;
    const unsigned char* pSrc = pFirst;
    if (nSize)
    {
        memcpy(tGap.pBegin, pSrc, nSize);
        pSrc += nSize;
    }
    for (const unsigned char* p = pSrc; p != pLast; ++p)
        pMid[p - pSrc] = *p;
    return pVector->pBegin + nOffset;
}
