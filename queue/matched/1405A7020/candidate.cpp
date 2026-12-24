struct Value_1405A7020;
void sub_00000001406FFCC0(Value_1405A7020* pValue);   // 0x00000001406FFCC0

struct Node_1405A7020
{
    Node_1405A7020* pNext;                          // 0x00
    unsigned long long nKey;                // 0x08
    unsigned long long aValue[2];           // 0x10
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1405A7020
{
    Node_1405A7020* pNode;
    Node_1405A7020** ppBucket;
    Node_1405A7020** ppEnd;

    Iterator_1405A7020(Node_1405A7020* p, Node_1405A7020** ppFirst, Node_1405A7020** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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
        if (pNode > (Node_1405A7020*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_1405AC2F0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1405A7020** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoad;                         // 0x18

    void Clear();   // 0x00000001405AC2F0

    __forceinline void Each()
    {
        if (!ppBuckets)
            return;
        Iterator_1405A7020 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_1405A7020*)0)
            it.SkipEmpty();
        for (; it.pNode; it.Next())
            sub_00000001406FFCC0((Value_1405A7020*)it.pNode->aValue);
    }
};

struct Object_1405AB6B0;
void sub_00000001405A7190(void* pThis);   // 0x00000001405A7190

struct Object_1405AB6B0
{
    void sub_00000001405AB6B0();   // 0x00000001405AB6B0
    char pad0000[0xA0];
    Map_1405AC2F0 tFirst;                   // 0xA0
    Map_1405AC2F0 tSecond;                  // 0xC0
    char pad00E0[0x1711 - 0xE0];
    bool bActive;                           // 0x1711

    void sub_00000001405A7020();
};

// When active, runs the two teardown steps, then releases every value of both maps and empties them.
// 0x00000001405A7020
void Object_1405AB6B0::sub_00000001405A7020()
{
    if (bActive)
    {
        sub_00000001405A7190(this);
        this->sub_00000001405AB6B0();
        tFirst.Each();
        tFirst.Clear();
        tSecond.Each();
        tSecond.Clear();
    }
}
