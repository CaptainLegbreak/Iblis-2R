// Looks up a pointer key in a hash map (fmix64 hash, chained buckets) and returns the address of the found value's
// member at +0x20, or null.
struct Value_00000001411459C0
{
    char _unk00[0x20];
    char tMember;                           // 0x20
};

struct Node_00000001411459C0
{
    Node_00000001411459C0* pNext;           // 0x00
    unsigned long long nKey;                // 0x08
    Value_00000001411459C0* pValue;         // 0x10
};

struct Map_00000001411459C0
{
    unsigned long long nBuckets;            // 0x00
    Node_00000001411459C0** ppBuckets;      // 0x08
};

static inline Node_00000001411459C0** FindLink_00000001411459C0(const Map_00000001411459C0* pMap, Node_00000001411459C0** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_00000001411459C0** ppLink = &ppBuckets[nHash & (pMap->nBuckets - 1)];
    for (Node_00000001411459C0* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x00000001411459C0
void* sub_00000001411459C0(const Map_00000001411459C0* pMap, unsigned long long nKey)
{
    Node_00000001411459C0** ppBuckets = pMap->ppBuckets;
    if (!ppBuckets)
        return 0;
    Node_00000001411459C0* pNode = *FindLink_00000001411459C0(pMap, ppBuckets, nKey);
    if (!pNode)
        return 0;
    return &pNode->pValue->tMember;
}
