struct Node_1413108F0
{
    Node_1413108F0* pNext;                  // 0x00
    void* pValue;                           // 0x08
};

struct Iterator_1413108F0
{
    Node_1413108F0* pNode;
    Node_1413108F0** ppBucket;
    Node_1413108F0** ppEnd;

    void Settle()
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
        if (pNode->pNext)
        {
            pNode = pNode->pNext;
            return;
        }
        pNode = nullptr;
        Settle();
    }
};

struct Registry_1413108F0
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBucketCount;        // 0x10
    Node_1413108F0** ppBuckets;             // 0x18
};

// Calls pfnVisit on the first object, then on every value in the hash table.
// 0x00000001413108F0
void sub_00000001413108F0(Registry_1413108F0* pThis, void (*pfnVisit)(void*))
{
    if (pThis->pFirst)
        pfnVisit(pThis->pFirst);
    Node_1413108F0** ppBuckets = pThis->ppBuckets;
    if (!ppBuckets)
        return;
    Iterator_1413108F0 it;
    it.pNode = *ppBuckets;
    it.ppBucket = ppBuckets;
    it.ppEnd = ppBuckets + pThis->nBucketCount;
    if (!it.pNode)
        it.Settle();
    while (it.pNode != nullptr)
    {
        pfnVisit(it.pNode->pValue);
        it.Next();
    }
}
