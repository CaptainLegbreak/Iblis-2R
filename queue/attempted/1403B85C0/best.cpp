// The STL heap's pop-hole step for an array of (object, priority) pairs: walks the hole down to a leaf, taking the
// larger child each time, then pushes the saved value back up from there (std::_Pop_heap_hole_by_index with
// _Push_heap_by_index inlined). Pairs order by priority, then by the object's id (no object sorts last).

struct Object_1403B85C0
{
    char pad[8];
    unsigned int nId;                     // 0x08
};

struct Entry_1403B85C0
{
    Object_1403B85C0* pObject;            // 0x00
    unsigned int nPriority;               // 0x08
};

static inline bool EntryLess_1403B85C0(const Entry_1403B85C0& left, const Entry_1403B85C0& right)
{
    if (left.nPriority < right.nPriority)
        return true;
    if (left.nPriority > right.nPriority)
        return false;
    unsigned int nLeft = 0xFFFFFFFFu;
    if (left.pObject)
        nLeft = left.pObject->nId;
    unsigned int nRight = right.pObject == nullptr ? 0xFFFFFFFFu : right.pObject->nId;
    return nLeft < nRight;
}

// 0x00000001403B85C0
void sub_00000001403B85C0(Entry_1403B85C0* pFirst, long long nHole, long long nBottom, Entry_1403B85C0* pValue)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (EntryLess_1403B85C0(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }

    for (long long nParent = (nHole - 1) >> 1; nHole > nTop && EntryLess_1403B85C0(pFirst[nParent], *pValue); nParent = (nHole - 1) >> 1)
    {
        pFirst[nHole] = pFirst[nParent];
        nHole = nParent;
    }
    pFirst[nHole] = *pValue;
}
