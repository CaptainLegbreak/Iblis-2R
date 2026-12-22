// Calls a virtual slot of the owner's first object and then of every object in its hash table, with the same four
// arguments each time.

void sub_0000000140519EE0(void* pObject, void* pFirst, int nSecond, void* pThird, void* pFourth);   // 0x0000000140519EE0
// iblis: differs the original reaches this call through a compiler vcall thunk

struct Node_141378FA0
{
    Node_141378FA0* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_141378FA0
{
    Node_141378FA0* pNode;
    Node_141378FA0** ppBucket;
    Node_141378FA0** ppEnd;

    Iterator_141378FA0(Node_141378FA0** ppBuckets, unsigned long long nBuckets)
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
        Node_141378FA0* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_141378FA0
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141378FA0** ppBuckets;             // 0x18

    void Visit(void* pFirstArg, int nSecondArg, void* pThirdArg, void* pFourthArg);
};

// 0x0000000141378FA0
void Owner_141378FA0::Visit(void* pFirstArg, int nSecondArg, void* pThirdArg, void* pFourthArg)
{
    if (pFirst)
        sub_0000000140519EE0(pFirst, pFirstArg, nSecondArg, pThirdArg, pFourthArg);
    if (!ppBuckets)
        return;
    for (Iterator_141378FA0 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_0000000140519EE0(it.pNode->pObject, pFirstArg, nSecondArg, pThirdArg, pFourthArg);
}
