// 0x0000000141101950  deleter for an object that registers ids with a global service: unregisters every id, then destroys it
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Service_141101950
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Unregister(int nId);
};
extern Service_141101950* g_0000000141EBC390;   // 0x0000000141EBC390

struct Node_141101950
{
    Node_141101950* pNext;                  // 0x00
    int nId;                                // 0x08
};

struct Iterator_141101950
{
    Node_141101950* pNode;                  // 0x00
    Node_141101950** ppBucket;              // 0x08

    Iterator_141101950() : pNode(nullptr) {}
    Iterator_141101950(Node_141101950** ppBegin, Node_141101950** ppEnd)
        : pNode(*ppBegin), ppBucket(ppBegin)
    {
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
};

struct D2BucketTable
{
    unsigned long long nBucketCount;        // 0x00
    Node_141101950** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_141101950 Begin()
    {
        Iterator_141101950 it;
        if (pBuckets)
            it = Iterator_141101950(pBuckets, pBuckets + nBucketCount);
        return it;
    }
};
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct Object_141101950
{
    char pad000[0x2A8];
    D2BucketTable tIds;                     // 0x2A8
};
void sub_000000014113DA20(Object_141101950* pObject);   // 0x000000014113DA20

// 0x0000000141101950
void sub_0000000141101950(void* pUnused, Object_141101950* pObject)
{
    if (!pObject)
        return;
    while (pObject->tIds.nSize)
    {
        Iterator_141101950 it = pObject->tIds.Begin();
        if (g_0000000141EBC390)
            g_0000000141EBC390->Unregister(it.pNode->nId);
    }
    Member_140079D20(&pObject->tIds);
    sub_000000014113DA20(pObject);
    GetAllocator()->Free(pObject);
}
