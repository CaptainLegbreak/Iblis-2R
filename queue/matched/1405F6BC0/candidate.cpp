struct Node_1405F6BC0
{
    Node_1405F6BC0* pNext;                    // 0x00
    void* pValue;                             // 0x08
    char unk0x10[0x20];
    const void* pKey;                         // 0x30
};

struct Map_1405F6BC0
{
    unsigned long long nBuckets;       // 0x00
    Node_1405F6BC0** ppBuckets;               // 0x08
};

struct Iterator_1405F6BC0
{
    Node_1405F6BC0* pNode;
    Node_1405F6BC0** ppBucket;
    Node_1405F6BC0** ppEnd;

    Iterator_1405F6BC0(Map_1405F6BC0* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            pNode = *ppBucket;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            if (pNode <= (Node_1405F6BC0*)0)
                SkipEmpty();
        }
    }

    void SkipEmpty()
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
        if (pNode > (Node_1405F6BC0*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Owner_1405F6BC0
{
    char unk0x00[0x28];
    Map_1405F6BC0 tMap;                       // 0x28
};

// Returns the value of the table entry with the given key, or null.
// 0x00000001405F6BC0
void* sub_00000001405F6BC0(Owner_1405F6BC0* pOwner, const void* pKey)
{
    for (Iterator_1405F6BC0 it(&pOwner->tMap); it.pNode; it.Next())
    {
        if (it.pNode->pKey == pKey)
            return it.pNode->pValue;
    }
    return nullptr;
}
