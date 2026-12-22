// Inserts nCount copies of a byte before pWhere: opens a gap, fills its assigned part and its raw part, and returns
// the position of the first inserted byte.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct ByteRange_140104BA0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pLast;    // 0x10
};

struct ByteVector_140104BA0
{
    unsigned char* pBegin;   // 0x00
    unsigned char* pEnd;     // 0x08
    unsigned char* pCap;     // 0x10
};

ByteRange_140104BA0* sub_0000000140105660(ByteVector_140104BA0* pVector, ByteRange_140104BA0* pResult, unsigned char* pWhere, unsigned long long nCount);   // 0x0000000140105660

// 0x00000001407CD6F0
unsigned char* sub_00000001407CD6F0(ByteVector_140104BA0* pVector, unsigned char* pWhere, unsigned long long nCount, const unsigned char* pValue)
{
    long long nOffset = pWhere - pVector->pBegin;
    ByteRange_140104BA0 tGap;
    sub_0000000140105660(pVector, &tGap, pWhere, nCount);
    unsigned char* pMid = tGap.pEnd;
    if (pMid - tGap.pBegin > 0)
        memset(tGap.pBegin, *pValue, pMid - tGap.pBegin);
    unsigned char* pLast = tGap.pLast;
    for (unsigned char* p = pMid; p != pLast; ++p)
        *p = *pValue;
    return pVector->pBegin + nOffset;
}
