void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct ByteRange_1400E84F0
{
    unsigned char* volatile pBegin;   // 0x00
    unsigned char* volatile pEnd;     // 0x08
    unsigned long long nUnknown10;   // 0x10
};

struct ByteVector_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};

ByteRange_1400E84F0* InsertGap(ByteVector_1400E84F0* pVector, ByteRange_1400E84F0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x00000001400E8FB0

// Inserts the bytes [pFirst, pLast) before pWhere: opens a gap, copies the two parts of the text into it and returns the position of the first inserted byte.
// 0x0000000140208540
unsigned char* sub_0000000140208540(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_1400E84F0 tGap;
    InsertGap(pVector, &tGap, pWhere, pLast - pFirst);
    unsigned char* pGap = tGap.pBegin;
    unsigned long long nSize = tGap.pEnd - pGap;
    const unsigned char* pSrc = pFirst;
    if (nSize)
    {
        memcpy(pGap, pSrc, nSize);
        pSrc += nSize;
    }
    memcpy(tGap.pEnd, pSrc, pLast - pSrc);
    return pVector->pBegin + nOffset;
}
