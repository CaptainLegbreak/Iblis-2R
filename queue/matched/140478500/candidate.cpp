struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Node_0000000140077380
{
    Node_0000000140077380* pNext;           // 0x00
    StringView_0000000140077380 tKey;       // 0x08
};
Node_0000000140077380* sub_0000000140077380(void* pTable, Node_0000000140077380* pBefore, const StringView_0000000140077380* pKey);   // 0x0000000140077380
unsigned long long sub_000000014005F960(const void* pKey, unsigned long long nKeyLength);   // 0x000000014005F960

struct Iterator_140478500
{
    Node_0000000140077380* pNode;           // 0x00
    Node_0000000140077380** ppBucket;       // 0x08
    Node_0000000140077380** ppEnd;          // 0x10
};

// A map from string views to strings: buckets of singly linked nodes.
struct sub_0000000140477D10_Table
{
    unsigned long long nBucketCount;        // 0x00
    Node_0000000140077380** ppBuckets;      // 0x08

    Node_0000000140077380** BucketsEnd() const { return ppBuckets + nBucketCount; }
    Iterator_140478500 Find(const StringView_0000000140077380& tKey);
};

// Finds the node of a key; the iterator holds its bucket and the end of the buckets.
// 0x0000000140478500
Iterator_140478500 sub_0000000140477D10_Table::Find(const StringView_0000000140077380& tKey)
{
    Node_0000000140077380** ppBucket = ppBuckets;
    if (!ppBucket)
    {
        Iterator_140478500 tEnd;
        Node_0000000140077380** const p = ppBucket + nBucketCount;
        tEnd.ppBucket = p;
        tEnd.ppEnd = p;
        tEnd.pNode = nullptr;
        return tEnd;
    }
    ppBucket += sub_000000014005F960(tKey.pData, tKey.nSize) & (nBucketCount - 1);
    // The callee never reads its first argument.
    Node_0000000140077380* const pNode = sub_0000000140077380(nullptr, reinterpret_cast<Node_0000000140077380*>(ppBucket), &tKey)->pNext;
    if (!pNode)
        ppBucket = BucketsEnd();
    Iterator_140478500 t;
    t.pNode = pNode;
    t.ppBucket = ppBucket;
    t.ppEnd = BucketsEnd();
    return t;
}
