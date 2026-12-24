// Finds a three-part key in a global chained hash map and returns an iterator {node, bucket, buckets end}; a key
// that is missing (or a map with no buckets yet) gives {null, end, end}. The key's parts are hashed with fmix64 and
// combined as fmix64(seed) ^ fmix64(part).

struct Key_140665550
{
    unsigned int nFirst;                    // 0x00
    int nSecond;                            // 0x04
    unsigned int nThird;                    // 0x08
};

struct Node_140665550
{
    Node_140665550* pNext;                  // 0x00
    Key_140665550 tKey;                     // 0x08
};

struct Iterator_140665550
{
    Node_140665550* pNode;                  // 0x00
    Node_140665550** ppBucket;              // 0x08
    Node_140665550** ppBucketsEnd;          // 0x10
};

extern unsigned long long g_0000000141999FB0;   // 0x0000000141999FB0  bucket count
extern Node_140665550** g_0000000141999FB8;   // 0x0000000141999FB8  buckets

inline unsigned long long Fmix64(unsigned long long nValue)
{
    nValue ^= nValue >> 33;
    nValue *= 0xff51afd7ed558ccdull;
    nValue ^= nValue >> 33;
    nValue *= 0xc4ceb9fe1a85ec53ull;
    nValue ^= nValue >> 33;
    return nValue;
}

inline void HashCombine(unsigned long long& nSeed, unsigned long long nValue)
{
    nSeed = Fmix64(nSeed) ^ Fmix64(nValue);
}

// The map is a single global; the original's first argument (the map) is unused because LTCG folded it to that
// global.
// 0x0000000140665550
Iterator_140665550* sub_0000000140665550(void* pMap, Iterator_140665550* pResult, const Key_140665550* pKey)
{
    Node_140665550** ppBuckets = g_0000000141999FB8;
    if (!ppBuckets)
    {
        Node_140665550** ppEnd = &ppBuckets[g_0000000141999FB0];
        pResult->pNode = 0;
        pResult->ppBucket = ppEnd;
        pResult->ppBucketsEnd = ppEnd;
        return pResult;
    }

    unsigned long long nHash = Fmix64(pKey->nFirst);
    HashCombine(nHash, pKey->nThird);
    HashCombine(nHash, (long long)pKey->nSecond);
    nHash = Fmix64(nHash);

    const unsigned long long nBucketCount = g_0000000141999FB0;
    Node_140665550** ppBucket = &ppBuckets[nHash & (nBucketCount - 1)];
    Node_140665550** ppLink = ppBucket;
    Node_140665550* pNode = *ppLink;
    while (pNode)
    {
        if (pKey->nFirst == pNode->tKey.nFirst && pKey->nSecond == pNode->tKey.nSecond && pKey->nThird == pNode->tKey.nThird)
        {
            pNode = *ppLink;
            break;
        }
        ppLink = &pNode->pNext;
        pNode = *ppLink;
    }
    if (!pNode)
        ppBucket = &ppBuckets[nBucketCount];
    pResult->pNode = pNode;
    pResult->ppBucket = ppBucket;
    pResult->ppBucketsEnd = &ppBuckets[nBucketCount];
    return pResult;
}
