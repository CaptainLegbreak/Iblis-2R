struct Value_14132A2D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Node_14132A2D0
{
    Node_14132A2D0* pNext;                  // 0x00
    Value_14132A2D0* pValue;                // 0x08
};

struct Map_14132A2D0
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    Node_14132A2D0** pBuckets;              // 0x40
};

inline Node_14132A2D0* FirstIn_14132A2D0(Node_14132A2D0* pNode, Node_14132A2D0**& pBucket, Node_14132A2D0** pEnd)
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

struct Iterator_14132A2D0
{
    Node_14132A2D0* pNode;
    Node_14132A2D0** pBucket;
    Node_14132A2D0** pEnd;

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
// 0x000000014132A2D0
void sub_000000014132A2D0(Map_14132A2D0* pMap)
{
    Node_14132A2D0** pBucket = pMap->pBuckets;
    if (!pBucket)
        return;
    Node_14132A2D0** pEnd = pBucket + pMap->nBuckets;
    Iterator_14132A2D0 it = { *pBucket, pBucket, pEnd };
    it.SkipEmpty();
    pBucket = it.pBucket;
    for (Node_14132A2D0* pNode = it.pNode; pNode;
         pNode = FirstIn_14132A2D0(pNode->pNext, pBucket, pEnd))
        pNode->pValue->Release();
}
