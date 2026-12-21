// The STL heap's pop-hole step for an array of C strings ordered by a byte-wise string compare: walks the hole down to a leaf, taking the
// larger child each time, then pushes the saved value back up from there (std::_Pop_heap_hole_by_index with
// _Push_heap_by_index inlined).

static inline int StringCompare_140854E00(const char* pLeft, const char* pRight)
{
    int nLeft = (unsigned char)*pLeft++;
    int nRight = (unsigned char)*pRight++;
    while (nLeft != 0 && nLeft == nRight)
    {
        nLeft = (unsigned char)*pLeft++;
        nRight = (unsigned char)*pRight++;
    }
    return nLeft - nRight;
}

static inline bool StringLess_140854E00(const char* pLeft, const char* pRight)
{
    return StringCompare_140854E00(pLeft, pRight) < 0;
}

// 0x0000000140854E00
void sub_0000000140854E00(const char** ppFirst, long long nHole, long long nBottom, const char*& pValue)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (StringLess_140854E00(ppFirst[nIdx], ppFirst[nIdx - 1]))
            --nIdx;
        ppFirst[nHole] = ppFirst[nIdx];
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        ppFirst[nHole] = ppFirst[nIdx - 1];
        nHole = nIdx - 1;
    }

    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && StringLess_140854E00(ppFirst[nParent], pValue); nParent = (nHole - 1) >> 1)
    {
        ppFirst[nHole] = ppFirst[nParent];
        nHole = nParent;
    }
    ppFirst[nHole] = pValue;
}
