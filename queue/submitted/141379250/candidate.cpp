// Calls a virtual slot of the owner's first object and then of every object in its hash table, with the same four
// arguments each time.

void sub_0000000141372CA8(void* pObject, void* pFirst, void* pSecond, void* pThird, void* pFourth);   // 0x0000000141372CA8
// iblis: differs the other declaration names no parameters; this caller passes the object and four arguments
// iblis: differs the original reaches this call through a compiler vcall thunk

struct Node_141379250
{
    Node_141379250* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_141379250
{
    Node_141379250* pNode;
    Node_141379250** ppBucket;
    Node_141379250** ppEnd;

    Iterator_141379250(Node_141379250** ppBuckets, unsigned long long nBuckets)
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
        Node_141379250* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_141379250
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141379250** ppBuckets;             // 0x18

    void Visit(void* pFirstArg, void* pSecondArg, void* pThirdArg, void* pFourthArg);
};

// 0x0000000141379250
void Owner_141379250::Visit(void* pFirstArg, void* pSecondArg, void* pThirdArg, void* pFourthArg)
{
    if (pFirst)
        sub_0000000141372CA8(pFirst, pFirstArg, pSecondArg, pThirdArg, pFourthArg);
    if (!ppBuckets)
        return;
    for (Iterator_141379250 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_0000000141372CA8(it.pNode->pObject, pFirstArg, pSecondArg, pThirdArg, pFourthArg);
}
