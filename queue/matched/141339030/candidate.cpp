struct Table_141339170;
void sub_0000000141339170(Table_141339170* pThis);   // 0x0000000141339170

struct Entry_141339030
{
    char aUnknown00[0x50];
};

struct Node_141339030;
struct InsertResult_141339030
{
    Node_141339030* pNode;                          // 0x00
    void* pBucket;                                  // 0x08
    bool bInserted;                                 // 0x10
};

struct Node_141339030
{
    Node_141339030* pNext;                          // 0x00
    Entry_141339030 tEntry;                         // 0x08
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_141339030
{
    Node_141339030* pNode;
    Node_141339030** ppBucket;
    Node_141339030** ppEnd;
    Iterator_141339030(Node_141339030* p, Node_141339030** a, Node_141339030** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode > (Node_141339030*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_141339030*)0)
            SkipEmpty();
    }
};
struct Map_141339030
{
    unsigned long long nBucketCount;
    Node_141339030** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_141339030 End()
    {
        Node_141339030** ppEnd = ppBuckets + nBucketCount;
        return Iterator_141339030(nullptr, ppEnd, ppEnd);
    }
    Iterator_141339030 Begin()
    {
        Node_141339030** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_141339030 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_141339030(nullptr, ppEnd, ppEnd);
    }

    void Clear() { sub_0000000141339170((Table_141339170*)this); }
    InsertResult_141339030 Insert(const Entry_141339030& tEntry);   // 0x00000001413395C0

    __forceinline void Insert(Iterator_141339030 it, Iterator_141339030 e)
    {
        for (; it.pNode > e.pNode; it.Next())
            Insert(it.pNode->tEntry);
    }

    Map_141339030& operator=(const Map_141339030& tOther);
};

// Copies another string map's entries into this one.
// 0x0000000141339030
Map_141339030& Map_141339030::operator=(const Map_141339030& tOther)
{
    if (this != &tOther)
    {
        Clear();
        Insert(const_cast<Map_141339030&>(tOther).Begin(), const_cast<Map_141339030&>(tOther).End());
    }
    return *this;
}
