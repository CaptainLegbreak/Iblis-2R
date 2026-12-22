struct Value_141145560
{
    virtual ~Value_141145560();
};

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct Node_141145560
{
    Node_141145560* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    Value_141145560* pValue;                        // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_141145560
{
    Node_141145560* pNode;
    Node_141145560** ppBucket;
    Node_141145560** ppEnd;
    Iterator_141145560(Node_141145560* p, Node_141145560** a, Node_141145560** b) : pNode(p), ppBucket(a), ppEnd(b) {}
    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void Next()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};
struct Map_141145560
{
    unsigned long long nBucketCount;
    Node_141145560** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_141145560 End()
    {
        Node_141145560** ppEnd = ppBuckets + nBucketCount;
        return Iterator_141145560(nullptr, ppEnd, ppEnd);
    }
    Iterator_141145560 Begin()
    {
        Node_141145560** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_141145560 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_141145560(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_141145560(Iterator_141145560 it, Iterator_141145560 e, F f)
{
    for (; it.pNode != e.pNode; it.Next())
        f(it.pNode->pValue);
}

inline void Delete_141145560(Value_141145560* pValue)
{
    delete pValue;
}

struct Table_141145560 : Map_141145560
{
    void sub_0000000141145560();
};

// Deletes every value held in the table, then frees its nodes and buckets.
// 0x0000000141145560
void Table_141145560::sub_0000000141145560()
{
    Each_141145560(Begin(), End(), Delete_141145560);
    Member_140079D20((D2BucketTable*)this);
}
