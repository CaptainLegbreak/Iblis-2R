// Calls slot 8 of the owner's first object and then of every object in its hash table, with the same two
// arguments each time.

void sub_0000000140519EBC(void* pObject, void* pFirst, void* pSecond);   // 0x0000000140519EBC
// iblis: differs the original reaches this call through a compiler vcall thunk (virtual slot 8)

struct Node_14136C930
{
    Node_14136C930* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_14136C930
{
    Node_14136C930* pNode;
    Node_14136C930** ppBucket;
    Node_14136C930** ppEnd;

    Iterator_14136C930(Node_14136C930** ppBuckets, unsigned long long nBuckets)
        : pNode(*ppBuckets), ppBucket(ppBuckets), ppEnd(ppBuckets + nBuckets)
    {
        if (!pNode)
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
        Node_14136C930* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_14136C930
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14136C930** ppBuckets;             // 0x18

    void Visit(void* pFirstArg, void* pSecondArg);
};

// 0x000000014136C930
void Owner_14136C930::Visit(void* pFirstArg, void* pSecondArg)
{
    if (pFirst)
        sub_0000000140519EBC(pFirst, pFirstArg, pSecondArg);
    if (!ppBuckets)
        return;
    for (Iterator_14136C930 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_0000000140519EBC(it.pNode->pObject, pFirstArg, pSecondArg);
}
