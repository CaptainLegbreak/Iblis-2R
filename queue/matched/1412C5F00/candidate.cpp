struct Value_1412C5F00
{
    virtual void Release();
};

struct Node_1412C5F00
{
    Node_1412C5F00* pNext;                  // 0x00
    Value_1412C5F00* pValue;                // 0x08
};

struct Map_1412C5F00
{
    char aUnknown00[0xE8];
    unsigned long long nBuckets;            // 0xE8
    Node_1412C5F00** pBuckets;              // 0xF0
};

inline Node_1412C5F00* FirstIn_1412C5F00(Node_1412C5F00* pNode, Node_1412C5F00**& pBucket, Node_1412C5F00** pEnd)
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

struct Iterator_1412C5F00
{
    Node_1412C5F00* pNode;
    Node_1412C5F00** pBucket;
    Node_1412C5F00** pEnd;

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
// 0x00000001412C5F00
void sub_00000001412C5F00(Map_1412C5F00* pMap)
{
    Node_1412C5F00** pBucket = pMap->pBuckets;
    if (!pBucket)
        return;
    Node_1412C5F00** pEnd = pBucket + pMap->nBuckets;
    Iterator_1412C5F00 it = { *pBucket, pBucket, pEnd };
    it.SkipEmpty();
    pBucket = it.pBucket;
    for (Node_1412C5F00* pNode = it.pNode; pNode;
         pNode = FirstIn_1412C5F00(pNode->pNext, pBucket, pEnd))
        pNode->pValue->Release();
}
