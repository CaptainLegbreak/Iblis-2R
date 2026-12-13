extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct Variant_0000000140C04310
{
    int nType;                     // +0x00
    const char* pData;             // +0x08
    unsigned long long nLength;    // +0x10
};

static inline int CompareStrings(const char* pA, unsigned long long nLengthA, const char* pB, unsigned long long nLengthB)
{
    unsigned long long nCount = nLengthB < nLengthA ? nLengthB : nLengthA;
    if (nCount)
    {
        int nResult = memcmp(pA, pB, nCount);
        if (nResult)
            return nResult;
    }
    return (int)nLengthA - (int)nLengthB;
}

// 0x0000000140C04310
bool sub_0000000140C04310(const Variant_0000000140C04310* pA, const Variant_0000000140C04310* pB)
{
    if ((unsigned)(pA->nType - 3) > 2)
        return pA->nType == *(const volatile int*)&pB->nType && CompareStrings(pA->pData, pA->nLength, pB->pData, pB->nLength) == 0;
    return pA->nType == *(const volatile int*)&pB->nType;
}
