// The STL heap's pop-hole step for an array of (object, priority) pairs: walks the hole down to a leaf, taking the
// larger child each time, then pushes the saved value back up from there (std::_Pop_heap_hole_by_index with
// _Push_heap_by_index inlined). Pairs order by priority, then by the object's id (no object sorts last).

struct Object_14036C890
{
    char pad[8];
    unsigned int nId;                     // 0x08
};

struct Entry_14036C890
{
    Object_14036C890* pObject;            // 0x00
    unsigned int nPriority;               // 0x08
};

static inline bool EntryLess_14036C890(const Entry_14036C890& left, const Entry_14036C890& right)
{
    if (left.nPriority < right.nPriority)
        return true;
    if (left.nPriority > right.nPriority)
        return false;
    int nLeft = 0xFFFFFFFFu;
    if (left.pObject)
        nLeft = left.pObject->nId;
    unsigned int nRight = right.pObject == nullptr ? 0xFFFFFFFFu : right.pObject->nId;
    return nLeft < nRight;
}

// 0x000000014036C890
void sub_000000014036C890(Entry_14036C890* pFirst, long long nHole, long long nBottom, Entry_14036C890* pValue)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (EntryLess_14036C890(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }

    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && EntryLess_14036C890(pFirst[nParent], *pValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = *pValue;
}
