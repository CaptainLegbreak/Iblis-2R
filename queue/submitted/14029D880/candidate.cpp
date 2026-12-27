struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_14029D880
{
    Node_14029D880* pNext;                  // 0x00
};
struct Iterator_14029D880
{
    Node_14029D880* pNode;          // 0x00
    Node_14029D880** ppBucket;      // 0x08
    Node_14029D880** ppEnd;         // 0x10

    Iterator_14029D880& operator++()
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
        return *this;
    }
};
// A chained hash table: its bucket count, bucket array and element count.
struct Map_14029D880
{
    unsigned long long nBuckets;    // 0x00
    Node_14029D880** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_14029D880 Erase(Iterator_14029D880 tFirst, const Iterator_14029D880& tLast);
    Iterator_14029D880 End()
    {
        Iterator_14029D880 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
    Iterator_14029D880 Erase(Iterator_14029D880 tWhere)
    {
        Node_14029D880** ppBucket = tWhere.ppBucket;
        Node_14029D880** ppLink = ppBucket;
        for (Node_14029D880* pNode = *ppLink; pNode; pNode = *ppLink)
        {
            if (pNode == tWhere.pNode)
            {
                Iterator_14029D880 tNext;
                tNext.pNode = pNode;
                tNext.ppBucket = ppBucket;
                tNext.ppEnd = ppBuckets + nBuckets;
                ++tNext;
                Node_14029D880* pNext = pNode->pNext;
                sub_0000000140B3AC60()->Free(pNode);
                *ppLink = pNext;
                --nCount;
                return tNext;
            }
            ppLink = &pNode->pNext;
        }
        return End();
    }
};

// Erases the entries from tFirst up to tLast; returns the iterator to what follows them.
// 0x000000014029D880
Iterator_14029D880 Map_14029D880::Erase(Iterator_14029D880 tFirst, const Iterator_14029D880& tLast)
{
    Iterator_14029D880 tWhere;
    tWhere.pNode = tFirst.pNode;
    tWhere.ppBucket = tFirst.ppBucket;
    tWhere.ppEnd = ppBuckets + nBuckets;
    while (tWhere.pNode != tLast.pNode)
        tWhere = Erase(tWhere);
    return tWhere;
}
