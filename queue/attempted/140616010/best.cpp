struct Value_140616010;
void sub_000000014076F9C0(Value_140616010* pValue);   // 0x000000014076F9C0

struct Node_140616010
{
    Node_140616010* pNext;                          // 0x00
    unsigned long long nKey;                // 0x08
    unsigned long long aValue[2];           // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_140616010
{
    Node_140616010* pNode;
    Node_140616010** ppBucket;
    Node_140616010** ppEnd;

    Iterator_140616010(Node_140616010* p, Node_140616010** ppFirst, Node_140616010** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_140616010*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_14061BAD0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140616010** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    void Clear();   // 0x000000014061BAD0

    __forceinline void Each()
    {
        if (!ppBuckets)
            return;
        Iterator_140616010 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_140616010*)0)
            it.SkipEmpty();
        for (; it.pNode; it.Next())
            sub_000000014076F9C0((Value_140616010*)it.pNode->aValue);
    }
};

struct Object_140616010;
void sub_0000000140616180(Object_140616010* pThis);   // 0x0000000140616180
void sub_000000014061AE90(Object_140616010* pThis);   // 0x000000014061AE90

struct Object_140616010
{
    char pad0000[0xA0];
    Map_14061BAD0 tFirst;                   // 0xA0
    Map_14061BAD0 tSecond;                  // 0xC0
    char pad00E0[0x1711 - 0xE0];
    bool bActive;                           // 0x1711

    void sub_0000000140616010();
};

// When active, runs the two teardown steps, then releases every value of both maps and empties them.
// 0x0000000140616010
void Object_140616010::sub_0000000140616010()
{
    if (bActive)
    {
        sub_0000000140616180(this);
        sub_000000014061AE90(this);
        tFirst.Each();
        tFirst.Clear();
        tSecond.Each();
        tSecond.Clear();
    }
}
