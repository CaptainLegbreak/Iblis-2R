// Visits the root object and then every value stored in the hash map, passing each to the visitor callback with the
// given context.
struct Object_141331F60;

void sub_0000000140519ED0(Object_141331F60* pObject, void* pContext);   // 0x0000000140519ED0
// iblis: differs the verified declaration is a placeholder void(); called here with the object and the context

struct Node_141331F60
{
    Node_141331F60* pNext;                  // 0x00
    Object_141331F60* pValue;               // 0x08
};

struct Iterator_141331F60
{
    Node_141331F60* pNode;
    Node_141331F60** ppBucket;
    Node_141331F60** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }

    Iterator_141331F60(Node_141331F60** ppFirst, Node_141331F60** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            SkipEmpty();
    }

    void Next()
    {
        if (!(pNode = pNode->pNext))
            SkipEmpty();
    }
};

struct Map_141331F60
{
    char unk0x00[8];
    Object_141331F60* pRoot;                // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141331F60** ppBuckets;             // 0x18

    void VisitAll(void* pContext);
};

// 0x0000000141331F60
void Map_141331F60::VisitAll(void* pContext)
{
    if (pRoot)
        sub_0000000140519ED0(pRoot, pContext);
    if (!ppBuckets)
        return;
    for (Iterator_141331F60 it(ppBuckets, ppBuckets + nBuckets); it.pNode; it.Next())
        sub_0000000140519ED0(it.pNode->pValue, pContext);
}
