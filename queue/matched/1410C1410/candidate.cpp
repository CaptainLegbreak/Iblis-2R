// Looks up a pointer key in a hash map (fmix64 hash, chained buckets) and returns the address of the found value's
// member at +0x40, or null.
struct Value_00000001410C1410
{
    char _unk00[0x40];
    char tMember;                           // 0x40
};

struct Node_00000001410C1410
{
    Node_00000001410C1410* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
    Value_00000001410C1410* pValue;         // 0x10
};

struct Map_00000001410C1410
{
    unsigned long long nBuckets;            // 0x00
    Node_00000001410C1410** ppBuckets;      // 0x08
};

static inline Node_00000001410C1410** FindLink_00000001410C1410(const Map_00000001410C1410* pMap, Node_00000001410C1410** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_00000001410C1410** ppLink = &ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_00000001410C1410* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x00000001410C1410
void* sub_00000001410C1410(const Map_00000001410C1410* pMap, unsigned long long nKey)
{
    Node_00000001410C1410** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_00000001410C1410* pNode = *FindLink_00000001410C1410(pMap, ppBuckets, nKey);
    if (!pNode)
        return 0;
    return &pNode->pValue->tMember;
}
