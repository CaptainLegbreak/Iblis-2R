// 0x0000000140C0FFE0  lane 2r-djd1
// Looks up the entry for one fixed type id in a hash map keyed by murmur3's 64-bit finalizer.
struct Node_140C0FFE0
{
    Node_140C0FFE0* pNext;      // 0x00
    unsigned long long nKey;    // 0x08
    void* pValue;               // 0x10
};

struct Map_140C0FFE0
{
    char pad00[0x38];
    unsigned long long nBucketCount;    // 0x38
    Node_140C0FFE0** ppBuckets;         // 0x40
};

extern unsigned long long g_000000014199B438;   // 0x000000014199B438

static __forceinline unsigned long long Hash_140C0FFE0(unsigned long long nKey)
{
    unsigned long long nHash = (nKey >> 33) ^ nKey;
    nHash *= 0xff51afd7ed558ccdULL;
    nHash = (nHash >> 33) ^ nHash;
    nHash *= 0xc4ceb9fe1a85ec53ULL;
    nHash ^= nHash >> 33;
    return nHash;
}

// 0x0000000140C0FFE0
void* sub_0000000140C0FFE0(Map_140C0FFE0* pMap)
{
    unsigned long long nKey = g_000000014199B438;
    unsigned long long nHash = Hash_140C0FFE0(nKey);
    Node_140C0FFE0* pNode = pMap->ppBuckets[(pMap->nBucketCount - 1) & nHash];
    for (;;)
    {
        if (nKey == pNode->nKey)
            return pNode->pValue;
        pNode = pNode->pNext;
    }
}
