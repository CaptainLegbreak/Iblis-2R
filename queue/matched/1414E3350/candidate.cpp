struct Key_1414E3350;
struct Node_1414E3350;

unsigned long long sub_00000001414FB3E0(const Key_1414E3350* pKey);   // 0x00000001414FB3E0
Node_1414E3350** sub_00000001414E3740(unsigned long long nBucket, Node_1414E3350** ppBucket, const Key_1414E3350* pKey);   // 0x00000001414E3740

struct Iterator_1414E3350
{
    Node_1414E3350* pNode;        // 0x00
    Node_1414E3350** ppBucket;    // 0x08
    Node_1414E3350** ppEnd;       // 0x10
};

// A chained hash map with a power-of-two bucket count.
struct Map_1414E3350
{
    unsigned long long nBuckets;      // 0x00
    Node_1414E3350** ppBuckets;       // 0x08

    Iterator_1414E3350 Find(const Key_1414E3350* pKey);
};

// Finds a key: the iterator holds the node, its bucket (the end when not found) and the end of the buckets.
// 0x00000001414E3350
Iterator_1414E3350 Map_1414E3350::Find(const Key_1414E3350* pKey)
{
    Iterator_1414E3350 tResult;
    if (!ppBuckets)
    {
        tResult.ppBucket = ppBuckets + nBuckets;
        tResult.ppEnd = ppBuckets + nBuckets;
        tResult.pNode = nullptr;
        return tResult;
    }
    unsigned long long nHash = sub_00000001414FB3E0(pKey);
    unsigned long long nBucket = nHash & (nBuckets - 1);
    Node_1414E3350** ppBucket = &ppBuckets[nBucket];
    Node_1414E3350* pNode = *sub_00000001414E3740(nBucket, ppBucket, pKey);
    if (!pNode)
        ppBucket = ppBuckets + nBuckets;
    tResult.ppEnd = ppBuckets + nBuckets;
    tResult.ppBucket = ppBucket;
    tResult.pNode = pNode;
    return tResult;
}
