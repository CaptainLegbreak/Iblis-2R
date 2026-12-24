// Returns the name of the entry with the given id in a table's hash map, or "???" when the table is missing, the id
// is negative or past the entry count, or no entry has that id.
struct Node_1407621A0
{
    Node_1407621A0* pNext;                  // 0x00
    const char* szName;                     // 0x08
    char unk0x10[0x30 - 0x10];
    int nId;                                // 0x30
};

struct Iterator_1407621A0
{
    Node_1407621A0* pNode;                  // 0x00
    Node_1407621A0** ppBucket;              // 0x08
    Node_1407621A0** ppEnd;                 // 0x10

    Iterator_1407621A0(Node_1407621A0** ppFirst, Node_1407621A0** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            SkipEmpty();
    }
    Iterator_1407621A0(Node_1407621A0* pAt, Node_1407621A0** ppAt, Node_1407621A0** ppLast) : pNode(pAt), ppBucket(ppAt), ppEnd(ppLast) {}

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    Iterator_1407621A0& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }
    Node_1407621A0& operator*() const { return *pNode; }
    bool operator!=(const Iterator_1407621A0& tOther) const { return pNode != tOther.pNode; }
};

struct Map_1407621A0
{
    unsigned long long nBuckets;            // 0x00
    Node_1407621A0** ppBuckets;             // 0x08
    unsigned long long nCount;              // 0x10

    Iterator_1407621A0 End()
    {
        Node_1407621A0** ppEnd = ppBuckets + nBuckets;
        return Iterator_1407621A0(nullptr, ppEnd, ppEnd);
    }
    Iterator_1407621A0 Begin()
    {
        Node_1407621A0** ppEnd = ppBuckets + nBuckets;
        return ppBuckets ? Iterator_1407621A0(ppBuckets, ppEnd) : Iterator_1407621A0(nullptr, ppEnd, ppEnd);
    }
};

struct Table_1407621A0
{
    char unk0x00[0x18];
    Map_1407621A0 tMap;                     // 0x18
};

// non-original: std::find_if
template <class _InIt, class _Pr> inline _InIt FindIf_1407621A0(_InIt _First, _InIt _Last, _Pr _Pred)
{
    for (; _First != _Last; ++_First)
    {
        if (_Pred(*_First))
            break;
    }
    return _First;
}

// 0x00000001407621A0
const char* sub_00000001407621A0(Table_1407621A0* pTable, int nId)
{
    if (pTable && nId >= 0 && (unsigned long long)nId < pTable->tMap.nCount)
    {
        Iterator_1407621A0 tIt = FindIf_1407621A0(pTable->tMap.Begin(), pTable->tMap.End(), [nId](const Node_1407621A0& tNode) { return tNode.nId == nId; });
        if (tIt != pTable->tMap.End())
            return (*tIt).szName;
    }
    return "???";
}
