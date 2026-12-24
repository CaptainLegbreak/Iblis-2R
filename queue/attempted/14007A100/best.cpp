// Returns the median of three strings, compared byte by byte and then by length.

#include <cstring>

struct StringView_000000014007A100
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};

inline int Compare_14007A100(const char* pLeft, unsigned long long nLeftSize, const char* pRight, unsigned long long nRightSize)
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

// 0x000000014007A100
const StringView_000000014007A100& sub_000000014007A100(const StringView_000000014007A100& tA, const StringView_000000014007A100& tB, const StringView_000000014007A100& tC)
{
    const char* pA = tA.pData;
    unsigned long long nA = tA.nSize;
    const char* pB = tB.pData;
    unsigned long long nB = tB.nSize;
    const char* pC = tC.pData;
    unsigned long long nC = tC.nSize;
    if (Compare_14007A100(pA, nA, pB, nB) < 0)
    {
        if (Compare_14007A100(pB, nB, pC, nC) < 0)
            return tB;
        if (Compare_14007A100(pA, nA, pC, nC) < 0)
            return tC;
        return tA;
    }
    if (Compare_14007A100(pA, nA, pC, nC) < 0)
        return tA;
    if (Compare_14007A100(pB, nB, pC, nC) < 0)
        return tC;
    return tB;
}
