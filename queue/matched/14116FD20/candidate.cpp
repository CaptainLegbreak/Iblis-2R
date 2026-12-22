struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pnValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_14116FD20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct SharedPtr_14116FD20
{
    void* pObject;                          // 0x00
    RefCount_14116FD20* pRep;               // 0x08

    ~SharedPtr_14116FD20()
    {
        RefCount_14116FD20* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long nWeaksOld = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaksOld - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Node_14116FD20
{
    Node_14116FD20* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    SharedPtr_14116FD20 tValue;             // 0x10
};

inline unsigned long long Hash_14116FD20(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_14116FD20** FindLink_14116FD20(Node_14116FD20** link, unsigned long long key)
{
    auto node = *link;
    while (node)
    {
        if (key == node->nKey)
            break;
        link = &node->pNext;
        node = *link;
    }
    return link;
}

struct Map_14116FD20
{
    unsigned long long nBucketCount;        // 0x00
    Node_14116FD20** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    void Erase(unsigned long long key)
    {
        struct View { unsigned long long nCount; Node_14116FD20** pp; } v = { nBucketCount, ppBuckets };
        if (!v.pp)
            return;
        Node_14116FD20** ppLink = &v.pp[Hash_14116FD20(key) & (v.nCount - 1)];
        Node_14116FD20* pFound = *FindLink_14116FD20(ppLink, key);
        if (!pFound)
            return;
        Node_14116FD20* pNode = *ppLink;
        while (pNode)
        {
            Node_14116FD20* pNext = pNode->pNext;
            if (pNode == pFound)
            {
                pNode->tValue.~SharedPtr_14116FD20();
                sub_0000000140BB4BD0()->Free(pNode);
                *ppLink = pNext;
                --nSize;
                return;
            }
            ppLink = &pNode->pNext;
            pNode = pNext;
        }
    }
};
extern Map_14116FD20* g_0000000141F66240;   // 0x0000000141F66240

// Drops the entry kept under the key, if there is one.
// 0x000000014116FD20
void sub_000000014116FD20(void* pUnused, unsigned long long nKey)
{
    if (g_0000000141F66240)
        g_0000000141F66240->Erase(nKey);
}
