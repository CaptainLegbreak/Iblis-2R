// Calls a virtual slot of the owner's first object and then of every object in its hash table, with the same four
// arguments each time.

void sub_0000000140519ED8(void* pObject, int nFirst, unsigned short nSecond, void* pThird, void* pFourth);   // 0x0000000140519ED8
// iblis: differs the original reaches this call through a compiler vcall thunk

struct Node_141378EA0
{
    Node_141378EA0* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_141378EA0
{
    Node_141378EA0* pNode;
    Node_141378EA0** ppBucket;
    Node_141378EA0** ppEnd;

    Iterator_141378EA0(Node_141378EA0** ppBuckets, unsigned long long nBuckets)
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
        Node_141378EA0* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_141378EA0
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141378EA0** ppBuckets;             // 0x18

    void Visit(int nFirstArg, unsigned short nSecondArg, void* pThirdArg, void* pFourthArg);
};

// 0x0000000141378EA0
void Owner_141378EA0::Visit(int nFirstArg, unsigned short nSecondArg, void* pThirdArg, void* pFourthArg)
{
    if (pFirst)
        sub_0000000140519ED8(pFirst, nFirstArg, nSecondArg, pThirdArg, pFourthArg);
    if (!ppBuckets)
        return;
    for (Iterator_141378EA0 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_0000000140519ED8(it.pNode->pObject, nFirstArg, nSecondArg, pThirdArg, pFourthArg);
}
