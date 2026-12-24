struct sub_0000000141479F00_Object;
void sub_0000000141479F00(sub_0000000141479F00_Object* pObject);   // 0x0000000141479F00

struct Node_141465B50
{
    Node_141465B50* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    sub_0000000141479F00_Object* pValue;            // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_141465B50
{
    Node_141465B50* pNode;
    Node_141465B50** ppBucket;
    Node_141465B50** ppEnd;
    Iterator_141465B50(Node_141465B50* p, Node_141465B50** a, Node_141465B50** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode > (Node_141465B50*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_141465B50*)0)
            SkipEmpty();
    }
};
struct Map_141465B50
{
    unsigned long long nBucketCount;
    Node_141465B50** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_141465B50 End()
    {
        Node_141465B50** ppEnd = ppBuckets + nBucketCount;
        return Iterator_141465B50(nullptr, ppEnd, ppEnd);
    }
    Iterator_141465B50 Begin()
    {
        Node_141465B50** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_141465B50 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_141465B50(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_141465B50(Iterator_141465B50 it, Iterator_141465B50 e, F f)
{
    for (; it.pNode > e.pNode; it.Next())
        f(it.pNode->pValue);
}

struct Object_141465B50
{
    char pad0x000[0x640];
    Map_141465B50 tEntries;                         // 0x640

    void sub_0000000141465B50();
};

// Flags every object in the map.
// 0x0000000141465B50
void Object_141465B50::sub_0000000141465B50()
{
    Each_141465B50(tEntries.Begin(), tEntries.End(), sub_0000000141479F00);
}
