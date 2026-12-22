struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_140D5F0E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A shared pointer: the object and its count block.
struct SharedPtr_140D5F0E0
{
    void* pObject;                          // 0x00
    RefCount_140D5F0E0* pRep;               // 0x08

    ~SharedPtr_140D5F0E0()
    {
        if (RefCount_140D5F0E0* p = pRep)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (n - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140D5F0E0
{
    Node_140D5F0E0* pNext;   // 0x00
    unsigned long long nKey; // 0x08
    SharedPtr_140D5F0E0 tValue;   // 0x10
};

struct Iterator_140D5F0E0
{
    Node_140D5F0E0* pNode;          // 0x00
    Node_140D5F0E0** ppBucket;      // 0x08
    Node_140D5F0E0** ppEnd;         // 0x10

    Iterator_140D5F0E0& operator++()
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
struct Map_140D5F0E0
{
    unsigned long long nBuckets;    // 0x00
    Node_140D5F0E0** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_140D5F0E0 Erase(const Iterator_140D5F0E0& tWhere);
    Iterator_140D5F0E0 End()
    {
        Iterator_140D5F0E0 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// Unlinks, destroys and frees the node at tWhere; returns the iterator to the next node (end when tWhere is not in
// its bucket).
// 0x0000000140D5F0E0
Iterator_140D5F0E0 Map_140D5F0E0::Erase(const Iterator_140D5F0E0& tWhere)
{
    Node_140D5F0E0** ppBucket = tWhere.ppBucket;
    Node_140D5F0E0** ppLink = ppBucket;
    for (Node_140D5F0E0* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_140D5F0E0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            ++tNext;
            Node_140D5F0E0* pNext = pNode->pNext;
            pNode->~Node_140D5F0E0();
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            return tNext;
        }
        ppLink = &pNode->pNext;
    }
    return End();
}
