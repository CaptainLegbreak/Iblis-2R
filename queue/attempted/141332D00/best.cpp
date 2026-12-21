struct C_140519ED0
{
    virtual void Slot0();
    virtual void Slot1(void* pFirst, void* pSecond);
};

struct Node_141332D00
{
    Node_141332D00* pNext;                  // 0x00
    C_140519ED0* pValue;                    // 0x08
};

struct Map_141332D00
{
    void* p00;
    C_140519ED0* pRoot;                     // 0x08
    unsigned long long nBucketCount;        // 0x10
    Node_141332D00** ppBuckets;             // 0x18

    void VisitAll(void* pFirst, void* pSecond);
};

// Walks the map's nodes bucket by bucket.
struct Iterator_141332D00
{
    Node_141332D00* pNode;
    Node_141332D00** ppBucket;
    Node_141332D00** ppEnd;

    Iterator_141332D00(Node_141332D00** ppFirst, Node_141332D00** ppLast) : pNode(*ppFirst), ppBucket(ppFirst), ppEnd(ppLast)
    {
        if (!pNode)
            NextBucket();
    }
    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                return;
        }
    }
    void operator++()
    {
        pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    return;
            }
        }
    }
};

// Calls slot 1 (through the member pointer) on the root object, then on every object in the hash map.
// 0x0000000141332D00
void Map_141332D00::VisitAll(void* pFirst, void* pSecond)
{
    void (C_140519ED0::*pfnVisit)(void*, void*) = &C_140519ED0::Slot1;
    if (pRoot)
        (pRoot->*pfnVisit)(pFirst, pSecond);
    if (!ppBuckets)
        return;
    for (Iterator_141332D00 it(ppBuckets, ppBuckets + nBucketCount); it.pNode; ++it)
        (it.pNode->pValue->*pfnVisit)(pFirst, pSecond);
}
