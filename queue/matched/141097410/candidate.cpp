struct Message_00000001411529D0;
struct Node_141097410
{
    Node_141097410* pNext;           // 0x00
    void* p08;                       // 0x08
    Message_00000001411529D0* pValue;                    // 0x10
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_141097410
{
    Node_141097410* pNode;
    Node_141097410** ppBucket;
    Node_141097410** ppEnd;

    Iterator_141097410(Node_141097410* p, Node_141097410** ppFirst, Node_141097410** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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

struct HashMap_141097410
{
    unsigned long long nBuckets;     // 0x00
    Node_141097410** ppBuckets;      // 0x08

    Iterator_141097410 Begin()
    {
        Iterator_141097410 it(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
        if (it.pNode <= (Node_141097410*)0)
            it.SkipEmpty();
        return it;
    }
};

struct Source_141097410;
HashMap_141097410* sub_0000000141094930(Source_141097410* pSource, unsigned int nKey);   // 0x0000000141094930
// iblis: differs the source starts with the map and the result is this typed map
struct Vector_0000000141095700
{
    Message_00000001411529D0* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Message_00000001411529D0* Add(const Message_00000001411529D0& tFrom);   // 0x0000000141095200
};

struct Config_141097410
{
    char unk000[0x2C0];
    unsigned int nKey;               // 0x2C0
};

struct Visitor_141097410
{
    char unk00[8];
    Config_141097410* pConfig;       // 0x08
    Vector_0000000141095700* pTarget;       // 0x10

    void Visit(Source_141097410* pSource);
};

// Hands every value in the source's map for this key to the target.
// 0x0000000141097410
void Visitor_141097410::Visit(Source_141097410* pSource)
{
    HashMap_141097410* pMap = sub_0000000141094930(pSource, pConfig->nKey);
    if (!pMap || !pMap->ppBuckets)
        return;
    for (Iterator_141097410 tIt = pMap->Begin(); tIt.pNode; tIt.Next())
        pTarget->Add(*tIt.pNode->pValue);
}
