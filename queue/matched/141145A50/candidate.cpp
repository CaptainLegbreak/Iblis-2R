// Looks up a pointer key in a hash map (fmix64 hash, chained buckets) and returns the address of the found value's
// member at +0x40, or null.
struct Value_0000000141145A50
{
    char _unk00[0x40];
    char tMember;                           // 0x40
};

struct Node_0000000141145A50
{
    Node_0000000141145A50* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
    Value_0000000141145A50* pValue;         // 0x10
};

struct Map_0000000141145A50
{
    unsigned long long nBuckets;            // 0x00
    Node_0000000141145A50** ppBuckets;      // 0x08
};

static inline Node_0000000141145A50** FindLink_0000000141145A50(const Map_0000000141145A50* pMap, Node_0000000141145A50** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_0000000141145A50** ppLink = &ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_0000000141145A50* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x0000000141145A50
void* sub_0000000141145A50(const Map_0000000141145A50* pMap, unsigned long long nKey)
{
    Node_0000000141145A50** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_0000000141145A50* pNode = *FindLink_0000000141145A50(pMap, ppBuckets, nKey);
    if (!pNode)
        return 0;
    return &pNode->pValue->tMember;
}
