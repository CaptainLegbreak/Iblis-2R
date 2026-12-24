// Source by chat 2r-cl07 (claude), released as a near miss; it matches since match.py learned more of what link-time code generation does.
// iblis: std:c++17

struct sub_0000000140C94720_Inner { char pad[0x18]; void* pKey; };
struct sub_0000000140C94720_Item { void* pVTable; sub_0000000140C94720_Inner* pInner; };
bool sub_0000000140C94720(sub_0000000140C94720_Item* pFirst, sub_0000000140C94720_Item* pSecond);   // 0x0000000140C94720
// iblis: differs the sort's comparison is a less-than predicate: this caller tests only the low byte (its result is 0 or 1)

// A 16-byte heap element, copied member by member.
struct Item_140C956A0 : sub_0000000140C94720_Item
{
    Item_140C956A0& operator=(const Item_140C956A0& o) { pVTable = o.pVTable; pInner = o.pInner; return *this; }
};

// The heap's ordering: the comparison function above.
struct Less_140C956A0
{
    bool operator()(const Item_140C956A0& tLeft, const Item_140C956A0& tRight) const { return sub_0000000140C94720((sub_0000000140C94720_Item*)&tLeft, (sub_0000000140C94720_Item*)&tRight); }
};

inline void PushHeapByIndex_140C956A0(Item_140C956A0* pFirst, long long nHole, long long nTop, Item_140C956A0& rValue, Less_140C956A0 tPred)
{
    while (nHole > nTop)
    {
        long long nIdx = (nHole - 1) >> 1;
        if (!tPred(pFirst[nIdx], rValue))
            break;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    pFirst[nHole] = rValue;
}

// Heap sift-down from a hole followed by a sift-up of the value (the standard library's pop-heap helper, by index).
// 0x0000000140C956A0
void sub_0000000140C956A0(Item_140C956A0* pFirst, long long nHole, long long nBottom, Item_140C956A0& rValue, Less_140C956A0 tPred)
{
    const long long nTop = nHole;
    long long nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (tPred(pFirst[nIdx], pFirst[nIdx - 1]))
            --nIdx;
        pFirst[nHole] = pFirst[nIdx];
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        pFirst[nHole] = pFirst[nIdx - 1];
        nHole = nIdx - 1;
    }
    PushHeapByIndex_140C956A0(pFirst, nHole, nTop, rValue, tPred);
}
