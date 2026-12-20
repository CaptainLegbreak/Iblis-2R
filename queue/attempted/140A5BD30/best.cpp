// Rehashes the id table for at least nMinBuckets buckets: picks the smallest power of two (8 or more) that keeps the
// load at or under the maximum, and if that changes anything, moves every node into a new bucket array and frees the
// old one.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_0000000140A5BD30
{
    Node_0000000140A5BD30* pNext;       // 0x00
    unsigned int nKey;                  // 0x08
};

struct Table_0000000140A5BD30
{
    unsigned long long nBuckets;        // 0x00  a power of two
    Node_0000000140A5BD30** ppBuckets;  // 0x08
    unsigned long long nCount;          // 0x10
    float fMaxLoad;                     // 0x18
};

static __forceinline unsigned long long Hash_0000000140A5BD30(unsigned long long nKey)
{
    nKey = (nKey ^ (nKey >> 33)) * 0xFF51AFD7ED558CCDull;
    nKey = (nKey ^ (nKey >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return nKey ^ (nKey >> 33);
}

// 0x0000000140A5BD30
void sub_0000000140A5BD30(Table_0000000140A5BD30* pThis, unsigned long long nMinBuckets)
{
    float fCount = (float)pThis->nCount;
    unsigned long long nNeeded = (unsigned long long)(fCount / pThis->fMaxLoad);
    if (fCount > (float)nNeeded * pThis->fMaxLoad)
        ++nNeeded;
    if (nNeeded < nMinBuckets)
        nNeeded = nMinBuckets;
    unsigned long long nBuckets = 8;
    while (nBuckets < nNeeded)
        nBuckets *= 2;
    if (nBuckets == pThis->nBuckets && pThis->ppBuckets)
        return;

    Node_0000000140A5BD30** ppNew =
        (Node_0000000140A5BD30**)sub_0000000140BB4BD0()->Allocate(nBuckets * sizeof(Node_0000000140A5BD30*), 16);
    for (unsigned long long i = 0; i < nBuckets; ++i)
        ppNew[i] = nullptr;

    Node_0000000140A5BD30** ppOld = pThis->ppBuckets;
    if (ppOld)
    {
        for (unsigned long long i = 0; i < pThis->nBuckets; ++i)
        {
            Node_0000000140A5BD30* pNode = ppOld[i];
            while (pNode)
            {
                Node_0000000140A5BD30* pNext = pNode->pNext;
                unsigned long long nBucket = Hash_0000000140A5BD30(pNode->nKey) & (nBuckets - 1);
                pNode->pNext = ppNew[nBucket];
                ppNew[nBucket] = pNode;
                pNode = pNext;
            }
            ppOld = pThis->ppBuckets;
        }
    }
    sub_0000000140BB4BD0()->Free(ppOld);
    pThis->ppBuckets = ppNew;
    pThis->nBuckets = nBuckets;
}
