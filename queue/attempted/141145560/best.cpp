struct D2BucketTable;
void sub_0000000140085E30(D2BucketTable* pTable);   // 0x0000000140085E30
// iblis: differs the bucket table is cleared the same way whatever its node type

// An object owned by the table; slot 0 of its vtable is the scalar deleting destructor.
struct Value_141145560
{
    virtual void Destroy(unsigned int nFlags);
};

struct Node_141145560
{
    Node_141145560* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Value_141145560* pValue;                // 0x10
};

struct Iterator_141145560
{
    Node_141145560* pNode;                  // 0x00
    Node_141145560** ppBucket;              // 0x08
    Node_141145560** ppEnd;                 // 0x10

    Iterator_141145560& operator++()
    {
        pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
        return *this;
    }
};

struct Table_141145560
{
    unsigned long long nBucketCount;        // 0x00
    Node_141145560** ppBuckets;             // 0x08

    Iterator_141145560 begin()
    {
        Node_141145560** ppEnd = ppBuckets + nBucketCount;
        Iterator_141145560 tIt;
        if (!ppBuckets)
        {
            tIt.pNode = nullptr;
            tIt.ppBucket = ppEnd;
            tIt.ppEnd = ppEnd;
            return tIt;
        }
        tIt.pNode = *ppBuckets;
        tIt.ppBucket = ppBuckets;
        tIt.ppEnd = ppEnd;
        if (!tIt.pNode)
        {
            for (++tIt.ppBucket; tIt.ppBucket < ppEnd; ++tIt.ppBucket)
            {
                tIt.pNode = *tIt.ppBucket;
                if (tIt.pNode)
                    break;
            }
        }
        return tIt;
    }

    void sub_0000000141145560();
};

// Deletes every value held in the table, then frees its nodes and buckets.
// 0x0000000141145560
void Table_141145560::sub_0000000141145560()
{
    for (Iterator_141145560 tIt = begin(); tIt.pNode; ++tIt)
    {
        if (tIt.pNode->pValue)
            tIt.pNode->pValue->Destroy(1);
    }
    sub_0000000140085E30((D2BucketTable*)this);
}
