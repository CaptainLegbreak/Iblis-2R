struct sub_0000000141508540_Object;
void sub_0000000141508540(sub_0000000141508540_Object* pObject);   // 0x0000000141508540

struct Node_1414F4180
{
    Node_1414F4180* pNext;                      // 0x00
    void* pKey;                                 // 0x08
    sub_0000000141508540_Object* pValue;        // 0x10
};

struct Iterator_1414F4180
{
    Node_1414F4180* pNode;
    Node_1414F4180** ppBucket;
    Node_1414F4180** ppEnd;

    Iterator_1414F4180(Node_1414F4180* node, Node_1414F4180** bucket, Node_1414F4180** end)
        : pNode(node), ppBucket(bucket), ppEnd(end)
    {
    }

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }

    Iterator_1414F4180& operator++()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
        return *this;
    }

    bool operator!=(const Iterator_1414F4180& other) const { return pNode != other.pNode; }
    Node_1414F4180& operator*() const { return *pNode; }
};

struct HashMap_1414F4180
{
    unsigned long long nBucketCount;            // 0x00
    Node_1414F4180** ppBuckets;                 // 0x08

    Iterator_1414F4180 begin()
    {
        Node_1414F4180** ppEnd = ppBuckets + nBucketCount;
        return ppBuckets ? First(ppEnd) : Iterator_1414F4180(nullptr, ppEnd, ppEnd);
    }
    Iterator_1414F4180 First(Node_1414F4180** ppEnd)
    {
        Iterator_1414F4180 it(*ppBuckets, ppBuckets, ppEnd);
        if (!it.pNode)
            it.SkipEmpty();
        return Iterator_1414F4180(it);
    }
    Iterator_1414F4180 end() { return Iterator_1414F4180(nullptr, nullptr, nullptr); }
};

struct Owner_1414F4180
{
    char pad0x000[0x640];
    HashMap_1414F4180 tObjects;                 // 0x640

    void sub_00000001414F4180();
};

// Flags every object in the map.
// 0x00000001414F4180
void Owner_1414F4180::sub_00000001414F4180()
{
    for (Node_1414F4180& tNode : tObjects)
        sub_0000000141508540(tNode.pValue);
}
