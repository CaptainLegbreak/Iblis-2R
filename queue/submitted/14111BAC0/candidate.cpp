struct Message_00000001411D7210;
struct Node_14111BAC0
{
    Node_14111BAC0* pNext;           // 0x00
    void* p08;                       // 0x08
    Message_00000001411D7210* pValue;                    // 0x10
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_14111BAC0
{
    Node_14111BAC0* pNode;
    Node_14111BAC0** ppBucket;
    Node_14111BAC0** ppEnd;

    Iterator_14111BAC0(Node_14111BAC0* p, Node_14111BAC0** ppFirst, Node_14111BAC0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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

struct HashMap_14111BAC0
{
    unsigned long long nBuckets;     // 0x00
    Node_14111BAC0** ppBuckets;      // 0x08

    Iterator_14111BAC0 Begin()
    {
        Iterator_14111BAC0 it(*ppBuckets, ppBuckets, ppBuckets + nBuckets);
        if (it.pNode <= (Node_14111BAC0*)0)
            it.SkipEmpty();
        return it;
    }
};

struct Source_14111BAC0;
HashMap_14111BAC0* sub_0000000141119120(Source_14111BAC0* pSource, unsigned int nKey);   // 0x0000000141119120
// iblis: differs the source starts with the map and the result is this typed map
struct Vector_0000000141119D50
{
    Message_00000001411D7210* pData;        // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Message_00000001411D7210* Add(const Message_00000001411D7210& tFrom);   // 0x0000000141119850
};

struct Config_14111BAC0
{
    char unk000[0x2C0];
    unsigned int nKey;               // 0x2C0
};

struct Visitor_14111BAC0
{
    char unk00[8];
    Config_14111BAC0* pConfig;       // 0x08
    Vector_0000000141119D50* pTarget;       // 0x10

    void Visit(Source_14111BAC0* pSource);
};

// Hands every value in the source's map for this key to the target.
// 0x000000014111BAC0
void Visitor_14111BAC0::Visit(Source_14111BAC0* pSource)
{
    HashMap_14111BAC0* pMap = sub_0000000141119120(pSource, pConfig->nKey);
    if (!pMap || !pMap->ppBuckets)
        return;
    for (Iterator_14111BAC0 tIt = pMap->Begin(); tIt.pNode; tIt.Next())
        pTarget->Add(*tIt.pNode->pValue);
}
