// Looks up a pointer key in the global hash table (fmix64 hash, chained buckets) and returns its value, or null.
struct Node_140C3A5C0
{
    Node_140C3A5C0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

extern unsigned long long g_0000000141D1ED40;   // 0x0000000141D1ED40
extern Node_140C3A5C0** g_0000000141D1ED48;   // 0x0000000141D1ED48

static inline Node_140C3A5C0** FindLink_140C3A5C0(Node_140C3A5C0** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_140C3A5C0** ppLink = &ppBuckets[nHash & (g_0000000141D1ED40 - 1)];
    for (Node_140C3A5C0* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x0000000140C3A5C0
void* sub_0000000140C3A5C0(unsigned long long nKey)
{
    Node_140C3A5C0** ppBuckets = g_0000000141D1ED48;
    if (!ppBuckets)
        return 0;
    Node_140C3A5C0* pNode = *FindLink_140C3A5C0(ppBuckets, nKey);
    if (!pNode)
        return 0;
    return pNode->pValue;
}
