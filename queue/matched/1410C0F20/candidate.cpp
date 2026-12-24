struct Value_1410C0F20
{
    virtual ~Value_1410C0F20();
};

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct Node_1410C0F20
{
    Node_1410C0F20* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    Value_1410C0F20* pValue;                        // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_1410C0F20
{
    Node_1410C0F20* pNode;
    Node_1410C0F20** ppBucket;
    Node_1410C0F20** ppEnd;
    Iterator_1410C0F20(Node_1410C0F20* p, Node_1410C0F20** a, Node_1410C0F20** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
struct Map_1410C0F20
{
    unsigned long long nBucketCount;
    Node_1410C0F20** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_1410C0F20 End()
    {
        Node_1410C0F20** ppEnd = ppBuckets + nBucketCount;
        return Iterator_1410C0F20(nullptr, ppEnd, ppEnd);
    }
    Iterator_1410C0F20 Begin()
    {
        Node_1410C0F20** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_1410C0F20 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_1410C0F20(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_1410C0F20(Iterator_1410C0F20 it, Iterator_1410C0F20 e, F f)
{
    for (; it.pNode != e.pNode; it.Next())
        f(it.pNode->pValue);
}

inline void Delete_1410C0F20(Value_1410C0F20* pValue)
{
    delete pValue;
}

struct Table_1410C0F20 : Map_1410C0F20
{
    void sub_00000001410C0F20();
};

// Deletes every value held in the table, then frees its nodes and buckets.
// 0x00000001410C0F20
void Table_1410C0F20::sub_00000001410C0F20()
{
    Each_1410C0F20(Begin(), End(), Delete_1410C0F20);
    Member_14006EFD0((D2BucketTable*)this);
}
