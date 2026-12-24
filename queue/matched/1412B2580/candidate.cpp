struct Table_1412B26C0;
void sub_00000001412B26C0(Table_1412B26C0* pThis);   // 0x00000001412B26C0

struct Entry_1412B2580
{
    char aUnknown00[0x50];
};

struct Node_1412B2580;
struct InsertResult_1412B2580
{
    Node_1412B2580* pNode;                          // 0x00
    void* pBucket;                                  // 0x08
    bool bInserted;                                 // 0x10
};

struct Node_1412B2580
{
    Node_1412B2580* pNext;                          // 0x00
    Entry_1412B2580 tEntry;                         // 0x08
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_1412B2580
{
    Node_1412B2580* pNode;
    Node_1412B2580** ppBucket;
    Node_1412B2580** ppEnd;
    Iterator_1412B2580(Node_1412B2580* p, Node_1412B2580** a, Node_1412B2580** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode > (Node_1412B2580*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1412B2580*)0)
            SkipEmpty();
    }
};
struct Map_1412B2580
{
    unsigned long long nBucketCount;
    Node_1412B2580** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_1412B2580 End()
    {
        Node_1412B2580** ppEnd = ppBuckets + nBucketCount;
        return Iterator_1412B2580(nullptr, ppEnd, ppEnd);
    }
    Iterator_1412B2580 Begin()
    {
        Node_1412B2580** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_1412B2580 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_1412B2580(nullptr, ppEnd, ppEnd);
    }

    void Clear() { sub_00000001412B26C0((Table_1412B26C0*)this); }
    InsertResult_1412B2580 Insert(const Entry_1412B2580& tEntry);   // 0x00000001412B2B10

    __forceinline void Insert(Iterator_1412B2580 it, Iterator_1412B2580 e)
    {
        for (; it.pNode > e.pNode; it.Next())
            Insert(it.pNode->tEntry);
    }

    Map_1412B2580& operator=(const Map_1412B2580& tOther);
};

// Copies another string map's entries into this one.
// 0x00000001412B2580
Map_1412B2580& Map_1412B2580::operator=(const Map_1412B2580& tOther)
{
    if (this != &tOther)
    {
        Clear();
        Insert(const_cast<Map_1412B2580&>(tOther).Begin(), const_cast<Map_1412B2580&>(tOther).End());
    }
    return *this;
}
