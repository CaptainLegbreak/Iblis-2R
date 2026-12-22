// The STL heap's pop-hole step for an array of 19-byte records ordered by their first 9 bytes (std::
// _Pop_heap_hole_by_index with _Push_heap_by_index inlined).
#include <string.h>

#pragma pack(push, 1)
struct Record_140B70FF0
{
    unsigned char aKey[9];
    unsigned char aRest[10];
};
#pragma pack(pop)

static inline bool Less_140B70FF0(const Record_140B70FF0& left, const Record_140B70FF0& right)
{
    return memcmp(&left, &right, 9) < 0;
}

// 0x0000000140B70FF0
void sub_0000000140B70FF0(Record_140B70FF0* pFirst, long long nHole, long long nBottom, Record_140B70FF0& tValue)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (Less_140B70FF0(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }

    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && Less_140B70FF0(pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
