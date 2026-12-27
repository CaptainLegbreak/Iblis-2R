struct Unit;
struct Value12_14029DB30
{
    unsigned int n0;                        // 0x00
    unsigned char n4;                       // 0x04
    unsigned short n6;                      // 0x06
    unsigned int n8;                        // 0x08
};
struct Entry_14029DB30
{
    unsigned int nKey;                      // 0x00
    Value12_14029DB30 tValue;               // 0x04
};
struct InsertResult_14029DB30
{
    void* pNode;                            // 0x00
    void* ppBucket;                         // 0x08
    void* ppEnd;                            // 0x10
    bool bInserted;                         // 0x18

    InsertResult_14029DB30(const InsertResult_14029DB30& t);
};
struct Node_14029BE40
{
    Node_14029BE40* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Value12_14029DB30 tValue;               // 0x0C
};
struct HashSet_14029DB30
{
    unsigned long long nBucketCount;        // 0x00
    Node_14029BE40** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    InsertResult_14029DB30 sub_000000014029DB30(const Entry_14029DB30& tEntry);   // 0x000000014029DB30
};
struct Sets_14029BE40
{
    HashSet_14029DB30 aSets[3];             // 0x00
};
inline HashSet_14029DB30* GetSet(Sets_14029BE40* pSets, unsigned char nSet)
{
    switch (nSet)
    {
    case 0:
        return &pSets->aSets[0];
    case 1:
        return &pSets->aSets[1];
    case 2:
        return &pSets->aSets[2];
    }
    return nullptr;
}
static __forceinline unsigned long long HashKey(unsigned long long h)
{
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
inline Node_14029BE40** FindLink(Node_14029BE40** ppLink, unsigned int nKey)
{
    Node_14029BE40* pNode = *ppLink;
    while (pNode)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    return ppLink;
}
struct Iterator_14029BE40
{
    Node_14029BE40* pNode;                  // 0x00
    Node_14029BE40** ppBucket;              // 0x08
    Node_14029BE40** ppEnd;                 // 0x10

    Iterator_14029BE40(Node_14029BE40* p, Node_14029BE40** b, Node_14029BE40** e) : pNode(p), ppBucket(b), ppEnd(e) {}
    bool operator==(const Iterator_14029BE40& t) const { return pNode == t.pNode; }
    bool operator!=(const Iterator_14029BE40& t) const { return pNode != t.pNode; }
};
inline Iterator_14029BE40 End(const HashSet_14029DB30& t) { Node_14029BE40** e = t.ppBuckets + t.nBucketCount; return Iterator_14029BE40(nullptr, e, e); }
inline Iterator_14029BE40 Find(const HashSet_14029DB30& t, unsigned int nKey)
{
    const Iterator_14029BE40 tEnd = End(t); if (!t.ppBuckets)
        return tEnd;
    Node_14029BE40** ppBucket = &t.ppBuckets[HashKey(nKey) & (t.nBucketCount - 1)];
    return Iterator_14029BE40(*FindLink(ppBucket, nKey), ppBucket, tEnd.ppEnd);
}
// The value under a key of one of the sets, or null.
// 0x000000014029BE40
Value12_14029DB30* sub_000000014029BE40(Sets_14029BE40* pSets, unsigned char nSet, unsigned int nKey)
{
    HashSet_14029DB30* pSet = GetSet(pSets, nSet);
    if (!pSet)
        return nullptr;
    const Iterator_14029BE40 it = Find(*pSet, nKey);
    if (it == End(*pSet))
        return nullptr;
    return &it.pNode->tValue;
}
