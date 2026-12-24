void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct ByteRange_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned long long nUnknown10;   // 0x10
};

struct ByteVector_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};

ByteRange_1400E84F0* InsertGap(ByteVector_1400E84F0* pVector, ByteRange_1400E84F0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x00000001400E8FB0

// Inserts the bytes [pFirst, pLast) before pWhere: opens a gap, copies the first part with memcpy and the rest byte by
// byte, and returns the position of the first inserted byte.
// 0x00000001400E84F0
unsigned char* sub_00000001400E84F0(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_1400E84F0 tGap;
    InsertGap(pVector, &tGap, pWhere, pLast - pFirst);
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
