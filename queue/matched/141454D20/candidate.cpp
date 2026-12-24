struct Key_141454D20;
struct Node_141454D20;

unsigned long long sub_000000014146CDB0(const Key_141454D20* pKey);   // 0x000000014146CDB0
Node_141454D20** sub_0000000141455110(unsigned long long nBucket, Node_141454D20** ppBucket, const Key_141454D20* pKey);   // 0x0000000141455110

struct Iterator_141454D20
{
    Node_141454D20* pNode;        // 0x00
    Node_141454D20** ppBucket;    // 0x08
    Node_141454D20** ppEnd;       // 0x10
};

// A chained hash map with a power-of-two bucket count.
struct Map_141454D20
{
    unsigned long long nBuckets;      // 0x00
    Node_141454D20** ppBuckets;       // 0x08

    Iterator_141454D20 Find(const Key_141454D20* pKey);
};

// Finds a key: the iterator holds the node, its bucket (the end when not found) and the end of the buckets.
// 0x0000000141454D20
Iterator_141454D20 Map_141454D20::Find(const Key_141454D20* pKey)
{
    Iterator_141454D20 tResult;
    if (!ppBuckets)
    {
        tResult.ppBucket = ppBuckets + nBuckets;
        tResult.ppEnd = ppBuckets + nBuckets;
        tResult.pNode = nullptr;
        return tResult;
    }
    unsigned long long nHash = sub_000000014146CDB0(pKey);
    unsigned long long nBucket = nHash & (nBuckets - 1);
    Node_141454D20** ppBucket = &ppBuckets[nBucket];
    Node_141454D20* pNode = *sub_0000000141455110(nBucket, ppBucket, pKey);
    if (!pNode)
        ppBucket = ppBuckets + nBuckets;
    tResult.ppEnd = ppBuckets + nBuckets;
    tResult.ppBucket = ppBucket;
    tResult.pNode = pNode;
    return tResult;
}
