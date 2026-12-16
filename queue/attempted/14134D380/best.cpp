struct IEntry_14134D380
{
    virtual void Release();
};

struct Node_14134D380
{
    Node_14134D380* pNext;          // 0x00
    IEntry_14134D380* pEntry;       // 0x08
};

struct Object_14134D380
{
    char aUnk00[0xE8];
    unsigned long long nBuckets;    // 0xE8
    Node_14134D380** ppBuckets;     // 0xF0
};

struct Iterator_14134D380
{
    Node_14134D380** ppBucket;
    Node_14134D380** ppEnd;
    Node_14134D380* pNode;

    void Settle()
    {
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd && !(pNode = *ppBucket); ++ppBucket)
                ;
        }
    }
};

// Calls the first virtual of every entry in the hash table at 0xE8.
// 0x000000014134D380
void sub_000000014134D380(Object_14134D380* pThis)
{
    if (!pThis->ppBuckets)
        return;
    Iterator_14134D380 it;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    it.pNode = *it.ppBucket;
    it.Settle();
    while (it.pNode)
    {
        it.pNode->pEntry->Release();
        it.pNode = it.pNode->pNext;
        it.Settle();
    }
}
