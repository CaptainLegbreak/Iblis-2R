// Calls a virtual slot of the owner's first object and then of every object in its hash table, with the same three
// arguments each time.

void sub_0000000141372C8C(void* pObject, void* pFirst, void* pSecond, void* pThird);   // 0x0000000141372C8C
// iblis: differs the original reaches this call through a compiler vcall thunk

struct Node_14136DDB0
{
    Node_14136DDB0* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_14136DDB0
{
    Node_14136DDB0* pNode;
    Node_14136DDB0** ppBucket;
    Node_14136DDB0** ppEnd;

    Iterator_14136DDB0(Node_14136DDB0** ppBuckets, unsigned long long nBuckets)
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
        Node_14136DDB0* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_14136DDB0
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_14136DDB0** ppBuckets;             // 0x18

    void Visit(void* pFirstArg, void* pSecondArg, void* pThirdArg);
};

// 0x000000014136DDB0
void Owner_14136DDB0::Visit(void* pFirstArg, void* pSecondArg, void* pThirdArg)
{
    if (pFirst)
        sub_0000000141372C8C(pFirst, pFirstArg, pSecondArg, pThirdArg);
    if (!ppBuckets)
        return;
    for (Iterator_14136DDB0 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_0000000141372C8C(it.pNode->pObject, pFirstArg, pSecondArg, pThirdArg);
}
