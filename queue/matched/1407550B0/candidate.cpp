struct IHandler_1407550B0
{
    virtual void Slot0();
    virtual int GetLevel();                 // 0x08
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Holder_1407550B0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };
    IHandler_1407550B0* Get() { return bHeap ? (IHandler_1407550B0*)(nWord & ~1ull) : (IHandler_1407550B0*)this; }
};

struct Node_1407550B0
{
    Node_1407550B0* pNext;                          // 0x00
    char pad08[0x150 - 0x08];
    Holder_1407550B0 tHandler;                      // 0x150
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1407550B0
{
    Node_1407550B0* pNode;
    Node_1407550B0** ppBucket;
    Node_1407550B0** ppEnd;

    Iterator_1407550B0(Node_1407550B0* p, Node_1407550B0** ppFirst, Node_1407550B0** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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

struct Map_1407550B0
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407550B0** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_1407550B0 First()
    {
        Iterator_1407550B0 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_1407550B0*)0)
            it.SkipEmpty();
        return it;
    }
};

extern char g_0000000141C1C018[];   // 0x0000000141C1C018

// The lowest level of the registered handlers, at most 3.
// 0x00000001407550B0
int sub_00000001407550B0()
{
    int nLevel = 3;
    Map_1407550B0& tMap = *(Map_1407550B0*)g_0000000141C1C018;
    if (tMap.ppBuckets)
    {
        for (Iterator_1407550B0 it = tMap.First(); it.pNode; it.Next())
        {
            if (it.pNode->tHandler.Get())
            {
                int n = it.pNode->tHandler.Get()->GetLevel();
                nLevel = nLevel < n ? nLevel : n;
            }
        }
    }
    return nLevel;
}
