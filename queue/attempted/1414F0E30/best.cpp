// Median of three positions in an array of string pointers, the strings ordered by their bytes (shorter first on a
// tie); returns the position of the median.
#include <string.h>

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18
};

static inline int Compare_1414F0E30(const String_140088E90& left, const String_140088E90& right)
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

static inline bool Less_1414F0E30(const String_140088E90* pLeft, const String_140088E90* pRight)
{
    return Compare_1414F0E30(*pLeft, *pRight) < 0;
}

struct Iter_1414F0E30
{
    String_140088E90** p;

    Iter_1414F0E30(String_140088E90** pAt) : p(pAt) {}
};

// 0x00000001414F0E30
Iter_1414F0E30 sub_00000001414F0E30(String_140088E90** pA, String_140088E90** pB, String_140088E90** pC)
{
    if (Less_1414F0E30(*pA, *pB))
    {
        if (Less_1414F0E30(*pB, *pC))
            return Iter_1414F0E30(pB);
        return Less_1414F0E30(*pA, *pC) ? Iter_1414F0E30(pC) : Iter_1414F0E30(pA);
    }
    if (Less_1414F0E30(*pA, *pC))
        return Iter_1414F0E30(pA);
    return Less_1414F0E30(*pB, *pC) ? Iter_1414F0E30(pC) : Iter_1414F0E30(pB);
}
