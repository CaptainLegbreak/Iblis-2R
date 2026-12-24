// Looks up a pointer key in the global hash table (fmix64 hash, chained buckets) and returns its value, or null.
struct Node_140BBF590
{
    Node_140BBF590* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    void* pValue;                           // 0x10
};

extern unsigned long long g_0000000141C2FB70;   // 0x0000000141C2FB70
extern Node_140BBF590** g_0000000141C2FB78;   // 0x0000000141C2FB78

static inline Node_140BBF590** FindLink_140BBF590(Node_140BBF590** ppBuckets, unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    Node_140BBF590** ppLink = &ppBuckets[nHash & (g_0000000141C2FB70 - 1)];
    for (Node_140BBF590* pNode = *ppLink; pNode; pNode = pNode->pNext)
    {
        if (nKey == pNode->nKey)
            break;
        ppLink = &pNode->pNext;
    }
    return ppLink;
}

// 0x0000000140BBF590
void* sub_0000000140BBF590(unsigned long long nKey)
{
    Node_140BBF590** ppBuckets = g_0000000141C2FB78;
    if (!ppBuckets)
        return 0;
    Node_140BBF590* pNode = *FindLink_140BBF590(ppBuckets, nKey);
    if (!pNode)
        return 0;
    return pNode->pValue;
}
