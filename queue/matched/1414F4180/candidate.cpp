struct sub_0000000141508540_Object;
void sub_0000000141508540(sub_0000000141508540_Object* pObject);   // 0x0000000141508540

struct Node_1414F4180
{
    Node_1414F4180* pNext;                          // 0x00
    unsigned long long nKey;                        // 0x08
    sub_0000000141508540_Object* pValue;            // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table. The game's iterator orders its node
// pointers (> and <=) where equality would do.
struct Iterator_1414F4180
{
    Node_1414F4180* pNode;
    Node_1414F4180** ppBucket;
    Node_1414F4180** ppEnd;
    Iterator_1414F4180(Node_1414F4180* p, Node_1414F4180** a, Node_1414F4180** b) : pNode(p), ppBucket(a), ppEnd(b) {}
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
        if (pNode > (Node_1414F4180*)0)
            pNode = pNode->pNext;
        if (pNode <= (Node_1414F4180*)0)
            SkipEmpty();
    }
};
struct Map_1414F4180
{
    unsigned long long nBucketCount;
    Node_1414F4180** ppBuckets;
    unsigned long long nSize;
    float fMaxLoad;

    Iterator_1414F4180 End()
    {
        Node_1414F4180** ppEnd = ppBuckets + nBucketCount;
        return Iterator_1414F4180(nullptr, ppEnd, ppEnd);
    }
    Iterator_1414F4180 Begin()
    {
        Node_1414F4180** ppEnd = ppBuckets + nBucketCount;
        if (ppBuckets)
        {
            Iterator_1414F4180 it(*ppBuckets, ppBuckets, ppEnd);
            if (!it.pNode) it.SkipEmpty();
            return it;
        }
        return Iterator_1414F4180(nullptr, ppEnd, ppEnd);
    }
};

// Calls f on every value in the range.
template <class F> __forceinline void Each_1414F4180(Iterator_1414F4180 it, Iterator_1414F4180 e, F f)
{
    for (; it.pNode > e.pNode; it.Next())
        f(it.pNode->pValue);
}

struct Object_1414F4180
{
    char pad0x000[0x640];
    Map_1414F4180 tEntries;                         // 0x640

    void sub_00000001414F4180();
};

// Flags every object in the map.
// 0x00000001414F4180
void Object_1414F4180::sub_00000001414F4180()
{
    Each_1414F4180(tEntries.Begin(), tEntries.End(), sub_0000000141508540);
}
