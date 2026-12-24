// Erases the node an iterator points at from a chained hash map and returns an iterator to the node after it (or
// the end when the node is not in its bucket).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1404A9D50
{
    Node_1404A9D50* pNext;                      // 0x00
};
struct Iterator_1404A9D50
{
    Node_1404A9D50* pNode;                      // 0x00
    Node_1404A9D50** ppBucket;                  // 0x08
    Node_1404A9D50** ppEnd;                     // 0x10

    void Advance()
    {
        if (pNode)
            pNode = pNode->pNext;
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
};
struct Map_1404A9D50
{
    unsigned long long nBuckets;                // 0x00
    Node_1404A9D50** ppBuckets;                 // 0x08
    unsigned long long nCount;                  // 0x10

    Iterator_1404A9D50 End()
    {
        Iterator_1404A9D50 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_1404A9D50 Erase(Iterator_1404A9D50 tWhere);
};

// 0x00000001404A9D50
Iterator_1404A9D50 Map_1404A9D50::Erase(Iterator_1404A9D50 tWhere)
{
    Node_1404A9D50** ppBucket = tWhere.ppBucket;
    Node_1404A9D50* pPrev = (Node_1404A9D50*)ppBucket;
    for (Node_1404A9D50* pNode = *ppBucket; pNode; pNode = pNode->pNext)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_1404A9D50 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            tNext.Advance();
            Node_1404A9D50* pAfter = pNode->pNext;
            sub_0000000140B3AC60()->Free(pNode);
            pPrev->pNext = pAfter;
            --nCount;
            return tNext;
        }
        pPrev = pNode;
    }
    return End();
}
