struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_141454DE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A shared pointer: the object and its count block.
struct SharedPtr_141454DE0
{
    void* pObject;                          // 0x00
    RefCount_141454DE0* pRep;               // 0x08

    ~SharedPtr_141454DE0()
    {
        if (RefCount_141454DE0* p = pRep)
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

struct Member_14146D800
{
    ~Member_14146D800();   // 0x00000001412B8BE0
    void* p;
};

// A hash node: the chain link, then the entry.
struct Node_141454DE0
{
    Node_141454DE0* pNext;   // 0x00
    Member_14146D800 tMember;               // 0x08
    char unk0x10[0x88 - 0x10];
    SharedPtr_141454DE0 tValue;             // 0x88
};

struct Iterator_141454DE0
{
    Node_141454DE0* pNode;          // 0x00
    Node_141454DE0** ppBucket;      // 0x08
    Node_141454DE0** ppEnd;         // 0x10

    Iterator_141454DE0& operator++()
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
struct Map_141454DE0
{
    unsigned long long nBuckets;    // 0x00
    Node_141454DE0** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_141454DE0 Erase(const Iterator_141454DE0& tWhere);
    Iterator_141454DE0 End()
    {
        Iterator_141454DE0 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// Unlinks, destroys and frees the node at tWhere; returns the iterator to the next node (end when tWhere is not in
// its bucket).
// 0x0000000141454DE0
Iterator_141454DE0 Map_141454DE0::Erase(const Iterator_141454DE0& tWhere)
{
    Node_141454DE0** ppBucket = tWhere.ppBucket;
    Node_141454DE0** ppLink = ppBucket;
    for (Node_141454DE0* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_141454DE0 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            ++tNext;
            Node_141454DE0* pNext = pNode->pNext;
            // the entry's first member, addressed before the shared pointer goes: the original keeps a register for it
            Member_14146D800* pMember = &pNode->tMember;
            pNode->tValue.~SharedPtr_141454DE0();
            pMember->~Member_14146D800();
            sub_0000000140B3AC60()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            return tNext;
        }
        ppLink = &pNode->pNext;
    }
    return End();
}
