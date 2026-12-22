typedef void (*Visit_1413344F0)(void* pObject, unsigned long long nValue);

struct Node_1413344F0
{
    Node_1413344F0* pNext;                  // 0x00
    void* pValue;                           // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_1413344F0
{
    Node_1413344F0* pNode;
    Node_1413344F0** ppBucket;
    Node_1413344F0** ppEnd;

    void NextBucket()
    {
        for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
        {
            pNode = *ppBucket;
            if (pNode)
                break;
        }
    }
};

struct Group_1413344F0
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_1413344F0** ppBuckets;             // 0x18
};

// Calls the callback with the value on the first member and then on every value in the map.
// 0x00000001413344F0
void sub_00000001413344F0(Group_1413344F0* pThis, Visit_1413344F0 pfnVisit, void* pUnused, const unsigned long long* pValue)
{
    if (pThis->pFirst)
        pfnVisit(pThis->pFirst, *pValue);
    if (!pThis->ppBuckets)
        return;
    Iterator_1413344F0 it;
    it.pNode = *pThis->ppBuckets;
    it.ppBucket = pThis->ppBuckets;
    it.ppEnd = pThis->ppBuckets + pThis->nBuckets;
    if ((unsigned long long)it.pNode <= 0)
        it.NextBucket();
    while (it.pNode)
    {
        pfnVisit(it.pNode->pValue, *pValue);
        if (it.pNode)
            it.pNode = it.pNode->pNext;
        if (!it.pNode)
            it.NextBucket();
    }
}
