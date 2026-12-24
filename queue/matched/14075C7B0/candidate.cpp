// Inserts nCount copies of a byte before pWhere: opens a gap, fills its assigned part and its raw part, and returns
// the position of the first inserted byte.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct ByteRange_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pLast;    // 0x10
};

struct ByteVector_1400E84F0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};

ByteRange_1400E84F0* InsertGap(ByteVector_1400E84F0* pVector, ByteRange_1400E84F0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x00000001400E8FB0

// 0x000000014075C7B0
unsigned char* sub_000000014075C7B0(ByteVector_1400E84F0* pVector, unsigned char* pWhere, unsigned long long nCount, const unsigned char* pValue)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_1400E84F0 tGap;
    InsertGap(pVector, &tGap, pWhere, nCount);
    unsigned char* pMid = tGap.pEnd;
    if (pMid - tGap.pBegin > 0)
        memset(tGap.pBegin, *pValue, pMid - tGap.pBegin);
    unsigned char* pLast = tGap.pLast;
    for (unsigned char* p = pMid; p != pLast; ++p)
        *p = *pValue;
    return pVector->pBegin + nOffset;
}
