// The STL heap's pop-hole step for 16-byte entries ordered by their number, then by their object's id (no object
// sorts last): walks the hole down to a leaf, taking the larger child each time, then pushes the saved value back up
// from there (std::_Pop_heap_hole_by_index with _Push_heap_by_index inlined, as 0x140854E00 does for strings).

struct Object_1403B7E10
{
    char pad00[8];
    unsigned int nId;                       // 0x08
};

struct Entry_1403B7E10
{
    Object_1403B7E10* pObject;              // 0x00
    unsigned int nOrder;                    // 0x08
    char pad0C[4];
};

static inline unsigned int Id_1403B7E10(const Object_1403B7E10* pObject)
{
    return !pObject ? 0xFFFFFFFF : pObject->nId;
}

static inline bool Less_1403B7E10(const Entry_1403B7E10& tLeft, const Entry_1403B7E10& tRight)
{
    if (tLeft.nOrder < tRight.nOrder)
        return true;
    if (tLeft.nOrder > tRight.nOrder)
        return false;
    return Id_1403B7E10(tLeft.pObject) < Id_1403B7E10(tRight.pObject);
}

// 0x00000001403B7E10
// non-original: __restrict, gives the original's order of loads and stores
void sub_00000001403B7E10(Entry_1403B7E10* __restrict pFirst, long long nHole, long long nBottom, Entry_1403B7E10& tValue)
{
    // non-original: used through a reference, which gives the original's order
    Entry_1403B7E10* __restrict& l_pFirst = pFirst;
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (Less_1403B7E10(l_pFirst[nIdx], l_pFirst[nIdx - 1]))
            --nIdx;
        l_pFirst[nHole] = l_pFirst[nIdx];
        nHole = nIdx;
    }

    if (nIdx == nBottom)
    {
        l_pFirst[nHole] = l_pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }

    for (long long nParent = (nHole - 1) / 2; nHole > nTop && Less_1403B7E10(l_pFirst[nParent], tValue); nParent = (nHole - 1) / 2)
    {
        l_pFirst[nHole] = l_pFirst[nParent];
        nHole = nParent;
    }
    l_pFirst[nHole] = tValue;
}
