struct Value_1412A3D20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Release();
};

struct Node_1412A3D20
{
    Node_1412A3D20* pNext;                  // 0x00
    Value_1412A3D20* pValue;                // 0x08
};

struct Map_1412A3D20
{
    char aUnknown00[0x38];
    unsigned long long nBuckets;            // 0x38
    Node_1412A3D20** pBuckets;              // 0x40
};

inline Node_1412A3D20* FirstIn_1412A3D20(Node_1412A3D20* pNode, Node_1412A3D20**& pBucket, Node_1412A3D20** pEnd)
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

struct Iterator_1412A3D20
{
    Node_1412A3D20* pNode;
    Node_1412A3D20** pBucket;
    Node_1412A3D20** pEnd;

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
// 0x00000001412A3D20
void sub_00000001412A3D20(Map_1412A3D20* pMap)
{
    Node_1412A3D20** pBucket = pMap->pBuckets;
    if (!pBucket)
        return;
    Node_1412A3D20** pEnd = pBucket + pMap->nBuckets;
    Iterator_1412A3D20 it = { *pBucket, pBucket, pEnd };
    it.SkipEmpty();
    pBucket = it.pBucket;
    for (Node_1412A3D20* pNode = it.pNode; pNode;
         pNode = FirstIn_1412A3D20(pNode->pNext, pBucket, pEnd))
        pNode->pValue->Release();
}
