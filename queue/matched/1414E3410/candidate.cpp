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

struct RefCount_1414E3410
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A shared pointer: the object and its count block.
struct SharedPtr_1414E3410
{
    void* pObject;                          // 0x00
    RefCount_1414E3410* pRep;               // 0x08

    ~SharedPtr_1414E3410()
    {
        if (RefCount_1414E3410* p = pRep)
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

struct Member_1414FBE30
{
    ~Member_1414FBE30();   // 0x000000014133F6A0
    void* p;
};

// A hash node: the chain link, then the entry.
struct Node_1414E3410
{
    Node_1414E3410* pNext;   // 0x00
    Member_1414FBE30 tMember;               // 0x08
    char unk0x10[0x88 - 0x10];
    SharedPtr_1414E3410 tValue;             // 0x88
};

struct Iterator_1414E3410
{
    Node_1414E3410* pNode;          // 0x00
    Node_1414E3410** ppBucket;      // 0x08
    Node_1414E3410** ppEnd;         // 0x10

    Iterator_1414E3410& operator++()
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
struct Map_1414E3410
{
    unsigned long long nBuckets;    // 0x00
    Node_1414E3410** ppBuckets;     // 0x08
    unsigned long long nCount;      // 0x10

    Iterator_1414E3410 Erase(const Iterator_1414E3410& tWhere);
    Iterator_1414E3410 End()
    {
        Iterator_1414E3410 tEnd;
        tEnd.pNode = nullptr;
        tEnd.ppBucket = ppBuckets + nBuckets;
        tEnd.ppEnd = ppBuckets + nBuckets;
        return tEnd;
    }
};

// Unlinks, destroys and frees the node at tWhere; returns the iterator to the next node (end when tWhere is not in
// its bucket).
// 0x00000001414E3410
Iterator_1414E3410 Map_1414E3410::Erase(const Iterator_1414E3410& tWhere)
{
    Node_1414E3410** ppBucket = tWhere.ppBucket;
    Node_1414E3410** ppLink = ppBucket;
    for (Node_1414E3410* pNode = *ppLink; pNode; pNode = *ppLink)
    {
        if (pNode == tWhere.pNode)
        {
            Iterator_1414E3410 tNext;
            tNext.pNode = pNode;
            tNext.ppBucket = ppBucket;
            tNext.ppEnd = ppBuckets + nBuckets;
            ++tNext;
            Node_1414E3410* pNext = pNode->pNext;
            // the entry's first member, addressed before the shared pointer goes: the original keeps a register for it
            Member_1414FBE30* pMember = &pNode->tMember;
            pNode->tValue.~SharedPtr_1414E3410();
            pMember->~Member_1414FBE30();
            sub_0000000140BB4BD0()->Free(pNode);
            *ppLink = pNext;
            --nCount;
            return tNext;
        }
        ppLink = &pNode->pNext;
    }
    return End();
}
