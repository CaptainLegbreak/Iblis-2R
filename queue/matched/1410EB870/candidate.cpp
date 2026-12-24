struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pnValue, long nAdd);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RefCount_1410EB870
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

struct SharedPtr_1410EB870
{
    void* pObject;                          // 0x00
    RefCount_1410EB870* pRep;               // 0x08

    ~SharedPtr_1410EB870()
    {
        RefCount_1410EB870* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            long nWeaksOld = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaksOld - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Node_1410EB870
{
    Node_1410EB870* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    SharedPtr_1410EB870 tValue;             // 0x10
};

inline unsigned long long Hash_1410EB870(unsigned long long x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

inline Node_1410EB870** FindLink_1410EB870(Node_1410EB870** link, unsigned long long key)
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

struct Map_1410EB870
{
    unsigned long long nBucketCount;        // 0x00
    Node_1410EB870** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    void Erase(unsigned long long key)
    {
        struct View { unsigned long long nCount; Node_1410EB870** pp; } v = { nBucketCount, ppBuckets };
        if (!v.pp)
            return;
        Node_1410EB870** ppLink = &v.pp[Hash_1410EB870(key) & (v.nCount - 1)];
        Node_1410EB870* pFound = *FindLink_1410EB870(ppLink, key);
        if (!pFound)
            return;
        Node_1410EB870* pNode = *ppLink;
        while (pNode)
        {
            Node_1410EB870* pNext = pNode->pNext;
            if (pNode == pFound)
            {
                pNode->tValue.~SharedPtr_1410EB870();
                sub_0000000140B3AC60()->Free(pNode);
                *ppLink = pNext;
                --nSize;
                return;
            }
            ppLink = &pNode->pNext;
            pNode = pNext;
        }
    }
};
extern Map_1410EB870* g_0000000141E76FD0;   // 0x0000000141E76FD0

// Drops the entry kept under the key, if there is one.
// 0x00000001410EB870
void sub_00000001410EB870(void* pUnused, unsigned long long nKey)
{
    if (g_0000000141E76FD0)
        g_0000000141E76FD0->Erase(nKey);
}
