struct IHandler_1407C5B00
{
    virtual void Slot0();
    virtual int GetLevel();                 // 0x08
};

// A callable: inline storage, or a tagged heap pointer in its first word.
struct Holder_1407C5B00
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nWord;
    };
    IHandler_1407C5B00* Get() { return bHeap ? (IHandler_1407C5B00*)(nWord & ~1ull) : (IHandler_1407C5B00*)this; }
};

struct Node_1407C5B00
{
    Node_1407C5B00* pNext;                          // 0x00
    char pad08[0x150 - 0x08];
    Holder_1407C5B00 tHandler;                      // 0x150
};

// Walks a chained hash map: the node, its bucket and the end of the bucket table.
struct Iterator_1407C5B00
{
    Node_1407C5B00* pNode;
    Node_1407C5B00** ppBucket;
    Node_1407C5B00** ppEnd;

    Iterator_1407C5B00(Node_1407C5B00* p, Node_1407C5B00** ppFirst, Node_1407C5B00** ppLast) : pNode(p), ppBucket(ppFirst), ppEnd(ppLast) {}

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

struct Map_1407C5B00
{
    unsigned long long nBucketCount;        // 0x00
    Node_1407C5B00** ppBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_1407C5B00 First()
    {
        Iterator_1407C5B00 it(*ppBuckets, ppBuckets, ppBuckets + nBucketCount);
        if (it.pNode <= (Node_1407C5B00*)0)
            it.SkipEmpty();
        return it;
    }
};

extern char g_0000000141D0B238[];   // 0x0000000141D0B238

// The lowest level of the registered handlers, at most 3.
// 0x00000001407C5B00
int sub_00000001407C5B00()
{
    int nLevel = 3;
    Map_1407C5B00& tMap = *(Map_1407C5B00*)g_0000000141D0B238;
    if (tMap.ppBuckets)
    {
        for (Iterator_1407C5B00 it = tMap.First(); it.pNode; it.Next())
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
