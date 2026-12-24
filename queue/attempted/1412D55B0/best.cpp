// Calls a virtual slot of the owner's first object and then of every object in its hash table, with the same three
// arguments each time.

void sub_00000001404ABB2C(void* pObject, void* pFirst, void* pSecond, int nThird);   // 0x00000001404ABB2C
// iblis: differs the original reaches this call through a compiler vcall thunk

struct Node_1412D55B0
{
    Node_1412D55B0* pNext;                  // 0x00
    void* pObject;                          // 0x08
};

// Walks every node of a chained hash table, bucket by bucket.
struct Iterator_1412D55B0
{
    Node_1412D55B0* pNode;
    Node_1412D55B0** ppBucket;
    Node_1412D55B0** ppEnd;

    Iterator_1412D55B0(Node_1412D55B0** ppBuckets, unsigned long long nBuckets)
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
        Node_1412D55B0* pNextNode = pNode->pNext;
        if (pNextNode)
            pNode = pNextNode;
        else
        {
            pNode = nullptr;
            Skip();
        }
    }
};

struct Owner_1412D55B0
{
    char _unk0x00[8];
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1412D55B0** ppBuckets;             // 0x18

    void Visit(void* pFirstArg, void* pSecondArg, int nThirdArg);
};

// 0x00000001412D55B0
void Owner_1412D55B0::Visit(void* pFirstArg, void* pSecondArg, int nThirdArg)
{
    if (pFirst)
        sub_00000001404ABB2C(pFirst, pFirstArg, pSecondArg, nThirdArg);
    if (!ppBuckets)
        return;
    for (Iterator_1412D55B0 it(ppBuckets, nBuckets); it.pNode; it.Next())
        sub_00000001404ABB2C(it.pNode->pObject, pFirstArg, pSecondArg, nThirdArg);
}
