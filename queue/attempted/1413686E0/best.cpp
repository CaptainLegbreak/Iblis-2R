// Visits the root object and then every value stored in the hash map, passing each to the visitor callback with the
// given arguments.
struct Object_1413686E0;

void sub_0000000140519ED0(Object_1413686E0* pObject, void* pArg1, void* pArg2, void* pArg3);   // 0x0000000140519ED0
// iblis: differs the verified declaration is a placeholder void(); called here with the object and the three arguments

struct Node_1413686E0
{
    Node_1413686E0* pNext;                  // 0x00
    Object_1413686E0* pValue;               // 0x08
};

struct Iterator_1413686E0
{
    Node_1413686E0* pNode;
    Node_1413686E0** ppBucket;
    Node_1413686E0** ppEnd;

    void SkipEmpty()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }

    Iterator_1413686E0(Node_1413686E0** ppFirst, Node_1413686E0** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            SkipEmpty();
    }

    void Next()
    {
        pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Map_1413686E0
{
    char unk0x00[8];
    Object_1413686E0* pRoot;                // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1413686E0** ppBuckets;             // 0x18

    void VisitAll(void* pArg1, void* pArg2, void* pArg3);
};

// 0x00000001413686E0
void Map_1413686E0::VisitAll(void* pArg1, void* pArg2, void* pArg3)
{
    if (pRoot)
        sub_0000000140519ED0(pRoot, pArg1, pArg2, pArg3);
    if (!ppBuckets)
        return;
    for (Iterator_1413686E0 it(ppBuckets, ppBuckets + nBuckets); it.pNode; it.Next())
        sub_0000000140519ED0(it.pNode->pValue, pArg1, pArg2, pArg3);
}
