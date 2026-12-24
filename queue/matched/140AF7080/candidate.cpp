// The STL heap's pop-hole step for an array of 19-byte records ordered by their first 9 bytes (std::
// _Pop_heap_hole_by_index with _Push_heap_by_index inlined).
#include <string.h>

#pragma pack(push, 1)
struct Record_140AF7080
{
    unsigned char aKey[9];
    unsigned char aRest[10];
};
#pragma pack(pop)

static inline bool Less_140AF7080(const Record_140AF7080& left, const Record_140AF7080& right)
{
    return memcmp(&left, &right, 9) < 0;
}

// 0x0000000140AF7080
void sub_0000000140AF7080(Record_140AF7080* pFirst, long long nHole, long long nBottom, Record_140AF7080& tValue)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (Less_140AF7080(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }

    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && Less_140AF7080(pFirst[nParent], tValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = tValue;
}
