// The STL heap's pop-hole step for an array of string pointers ordered by the strings' bytes (shorter first on a
// tie): walks the hole down to a leaf, then pushes the saved value back up (std::_Pop_heap_hole_by_index with
// _Push_heap_by_index inlined). Moving an element moves the pointed-to string's contents.
#include <string.h>

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

static inline int Compare_1414F0F90(const String_140088E90& left, const String_140088E90& right)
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

static inline bool Less_1414F0F90(const String_140088E90* pLeft, const String_140088E90* pRight)
{
    return Compare_1414F0F90(*pLeft, *pRight) < 0;
}

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_1414F0F90 { String_140088E90** value; };
// 0x00000001414F0F90
void sub_00000001414F0F90(Param0_1414F0F90 ppFirst_p, long long nHole, long long nBottom, String_140088E90* pValue)
{
    String_140088E90** ppFirst = ppFirst_p.value;
    long long nIdx = 2 * nHole + 2;
    const long long nTop = nHole;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (Less_1414F0F90(ppFirst[nIdx], ppFirst[nIdx - 1]))
            --nIdx;
        ppFirst[nHole]->MoveFrom(*ppFirst[nIdx]);
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        ppFirst[nHole]->MoveFrom(*ppFirst[nIdx - 1]);
        nHole = nIdx - 1;
    }

    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && Less_1414F0F90(ppFirst[nParent], pValue); nParent = (nHole - 1) >> 1)
    {
        ppFirst[nHole]->MoveFrom(*ppFirst[nParent]);
        nHole = nParent;
    }
    ppFirst[nHole]->MoveFrom(*pValue);
}
