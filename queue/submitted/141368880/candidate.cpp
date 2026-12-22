// Calls a virtual slot of the owner's first object and then of every object in its hash table, with the same three
// arguments each time.

void sub_0000000140519ED8(void* pObject, void* pFirst, void* pSecond, int nThird);   // 0x0000000140519ED8
// iblis: differs the original reaches this call through a compiler vcall thunk

struct Node_141368880
{
    Node_141368880* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_141368880
{
    Node_141368880* pNode;
    Node_141368880** ppBucket;
    Node_141368880** ppEnd;

    Iterator_141368880(Node_141368880** ppBuckets, unsigned long long nBuckets)
        : pNode(*ppBuckets), ppBucket(ppBuckets), ppEnd(ppBuckets + nBuckets)
    {
        if ((unsigned long long)pNode <= 0)
            Skip();
    }
    void Skip()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
    void Next()
    {
        Node_141368880* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_141368880
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141368880** ppBuckets;             // 0x18

    void Visit(void* pFirstArg, void* pSecondArg, int nThirdArg);
};

// 0x0000000141368880
void Owner_141368880::Visit(void* pFirstArg, void* pSecondArg, int nThirdArg)
{
    if (pFirst)
        sub_0000000140519ED8(pFirst, pFirstArg, pSecondArg, nThirdArg);
    if (!ppBuckets)
        return;
    for (Iterator_141368880 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_0000000140519ED8(it.pNode->pObject, pFirstArg, pSecondArg, nThirdArg);
}
