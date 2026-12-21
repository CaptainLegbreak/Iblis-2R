// Returns the median of three strings, compared byte by byte and then by length.

#include <cstring>

struct StringView_0000000140088F50
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

inline int Compare_140088F50(const char* pLeft, unsigned long long nLeftSize, const char* pRight, unsigned long long nRightSize)
{
    unsigned long long nCount = nRightSize < nLeftSize ? nRightSize : nLeftSize;
    if (nCount)
    {
        int nResult = memcmp(pLeft, pRight, nCount);
        if (nResult)
            return nResult;
    }
    return (int)nLeftSize - (int)nRightSize;
}

// 0x0000000140088F50
const StringView_0000000140088F50& sub_0000000140088F50(const StringView_0000000140088F50& tA, const StringView_0000000140088F50& tB, const StringView_0000000140088F50& tC)
{
    const char* pA = tA.pData;
    unsigned long long nA = tA.nSize;
    const char* pB = tB.pData;
    unsigned long long nB = tB.nSize;
    const char* pC = tC.pData;
    unsigned long long nC = tC.nSize;
    if (Compare_140088F50(pA, nA, pB, nB) < 0)
    {
        if (Compare_140088F50(pB, nB, pC, nC) < 0)
            return tB;
        if (Compare_140088F50(pA, nA, pC, nC) < 0)
            return tC;
        return tA;
    }
    if (Compare_140088F50(pA, nA, pC, nC) < 0)
        return tA;
    if (Compare_140088F50(pB, nB, pC, nC) < 0)
        return tC;
    return tB;
}
