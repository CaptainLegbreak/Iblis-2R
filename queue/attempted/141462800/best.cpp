// Median of three positions in an array of string pointers, the strings ordered by their bytes (shorter first on a
// tie); returns the position of the median.
#include <string.h>

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18
};

static inline int Compare_141462800(const String_14007A040& left, const String_14007A040& right)
{
    unsigned long long nCount = right.nSize < left.nSize ? right.nSize : left.nSize;
    if (nCount)
    {
        int nResult = memcmp(left.pData, right.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)left.nSize - (int)right.nSize;
}

static inline bool Less_141462800(const String_14007A040* pLeft, const String_14007A040* pRight)
{
    return Compare_141462800(*pLeft, *pRight) < 0;
}

struct Iter_141462800
{
    String_14007A040** p;

    Iter_141462800(String_14007A040** pAt) : p(pAt) {}
};

// 0x0000000141462800
Iter_141462800 sub_0000000141462800(String_14007A040** pA, String_14007A040** pB, String_14007A040** pC)
{
    if (Less_141462800(*pA, *pB))
    {
        if (Less_141462800(*pB, *pC))
            return Iter_141462800(pB);
        return Less_141462800(*pA, *pC) ? Iter_141462800(pC) : Iter_141462800(pA);
    }
    if (Less_141462800(*pA, *pC))
        return Iter_141462800(pA);
    return Less_141462800(*pB, *pC) ? Iter_141462800(pC) : Iter_141462800(pB);
}
