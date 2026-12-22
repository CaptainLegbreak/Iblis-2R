typedef void (*Visit_141382A20)(void* pObject, unsigned short nValue);

struct Node_141382A20
{
    Node_141382A20* pNext;                  // 0x00
    void* pValue;                           // 0x08
};

// A bucket iterator: the node, its bucket and the end of the bucket array.
struct Iterator_141382A20
{
    Node_141382A20* pNode;
    Node_141382A20** ppBucket;
    Node_141382A20** ppEnd;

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

struct Group_141382A20
{
    void* pVtbl;                            // 0x00
    void* pFirst;                           // 0x08
    unsigned long long nBuckets;            // 0x10
    Node_141382A20** ppBuckets;             // 0x18
};

// Calls the callback with the value on the first member and then on every value in the map.
// 0x0000000141382A20
void sub_0000000141382A20(Group_141382A20* pThis, Visit_141382A20 pfnVisit, void* pUnused, const unsigned short* pValue)
{
    if (pThis->pFirst)
        pfnVisit(pThis->pFirst, *pValue);
    if (!pThis->ppBuckets)
        return;
    Iterator_141382A20 it;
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
