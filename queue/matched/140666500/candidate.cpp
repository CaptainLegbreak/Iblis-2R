struct Node_140666500
{
    Node_140666500* pNext;                    // 0x00
    void* pValue;                             // 0x08
    char unk0x10[0x20];
    const void* pKey;                         // 0x30
};

struct Map_140666500
{
    unsigned long long nBuckets;       // 0x00
    Node_140666500** ppBuckets;               // 0x08
};

struct Iterator_140666500
{
    Node_140666500* pNode;
    Node_140666500** ppBucket;
    Node_140666500** ppEnd;

    Iterator_140666500(Map_140666500* pTable) : pNode(0), ppBucket(0), ppEnd(0)
    {
        if (pTable->ppBuckets)
        {
            ppBucket = pTable->ppBuckets;
            pNode = *ppBucket;
            ppEnd = pTable->ppBuckets + pTable->nBuckets;
            if (pNode <= (Node_140666500*)0)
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
        if (pNode > (Node_140666500*)0)
            pNode = pNode->pNext;
        if (!pNode)
            SkipEmpty();
    }
};

struct Owner_140666500
{
    char unk0x00[0x28];
    Map_140666500 tMap;                       // 0x28
};

// Returns the value of the table entry with the given key, or null.
// 0x0000000140666500
void* sub_0000000140666500(Owner_140666500* pOwner, const void* pKey)
{
    for (Iterator_140666500 it(&pOwner->tMap); it.pNode; it.Next())
    {
        if (it.pNode->pKey == pKey)
            return it.pNode->pValue;
    }
    return nullptr;
}
