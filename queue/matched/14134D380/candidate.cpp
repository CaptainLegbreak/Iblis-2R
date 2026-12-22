struct Value_14134D380
{
    virtual void Release();
};

struct Node_14134D380
{
    Node_14134D380* pNext;                  // 0x00
    Value_14134D380* pValue;                // 0x08
};

struct Map_14134D380
{
    char aUnknown00[0xE8];
    unsigned long long nBuckets;            // 0xE8
    Node_14134D380** pBuckets;              // 0xF0
};

inline Node_14134D380* FirstIn_14134D380(Node_14134D380* pNode, Node_14134D380**& pBucket, Node_14134D380** pEnd)
{
    if (!pNode)
    {
        ++pBucket;
        if (pBucket >= pEnd)
            return nullptr;
        do
        {
            pNode = *pBucket;
            if (pNode)
                break;
            ++pBucket;
        } while (pBucket < pEnd);
    }
    return pNode;
}

struct Iterator_14134D380
{
    Node_14134D380* pNode;
    Node_14134D380** pBucket;
    Node_14134D380** pEnd;

    void SkipEmpty()
    {
        if (!pNode)
        {
            for (++pBucket; pBucket < pEnd; ++pBucket)
            {
                pNode = *pBucket;
                if (pNode)
                    break;
            }
        }
    }
};

// Releases every value held in the map's buckets.
// 0x000000014134D380
void sub_000000014134D380(Map_14134D380* pMap)
{
    Node_14134D380** pBucket = pMap->pBuckets;
    if (!pBucket)
        return;
    Node_14134D380** pEnd = pBucket + pMap->nBuckets;
    Iterator_14134D380 it = { *pBucket, pBucket, pEnd };
    it.SkipEmpty();
    pBucket = it.pBucket;
    for (Node_14134D380* pNode = it.pNode; pNode;
         pNode = FirstIn_14134D380(pNode->pNext, pBucket, pEnd))
        pNode->pValue->Release();
}
