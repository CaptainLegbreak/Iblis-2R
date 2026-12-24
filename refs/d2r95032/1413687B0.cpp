// Ported by tools/clone_port.py from the verified 0x00000001413602F0 (Owner_1413602F0::Visit): the same code once relocations are masked.
// Calls a virtual slot of the owner's first object and then of every object in its hash table, with the same three
// arguments each time.

void sub_0000000140519EA4(void* pObject, void* pFirst, void* pSecond, int nThird);   // 0x0000000140519EA4
// iblis: differs the original reaches this call through a compiler vcall thunk

struct Node_1413602F0
{
    Node_1413602F0* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_1413602F0
{
    Node_1413602F0* pNode;
    Node_1413602F0** ppBucket;
    Node_1413602F0** ppEnd;

    Iterator_1413602F0(Node_1413602F0** ppBuckets, unsigned long long nBuckets)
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
        Node_1413602F0* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_1413602F0
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1413602F0** ppBuckets;             // 0x18

    void sub_00000001413687B0(void* pFirstArg, void* pSecondArg, int nThirdArg);
};

// 0x00000001413687B0
void Owner_1413602F0::sub_00000001413687B0(void* pFirstArg, void* pSecondArg, int nThirdArg)
{
    if (pFirst)
        sub_0000000140519EA4(pFirst, pFirstArg, pSecondArg, nThirdArg);
    if (!ppBuckets)
        return;
    for (Iterator_1413602F0 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_0000000140519EA4(it.pNode->pObject, pFirstArg, pSecondArg, nThirdArg);
}
