// 0x000000014107D4E0  deleter for an object that registers ids with a global service: unregisters every id, then destroys it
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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Service_14107D4E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Unregister(int nId);
};
extern Service_14107D4E0* g_0000000141DCCFC0;   // 0x0000000141DCCFC0

struct Node_14107D4E0
{
    Node_14107D4E0* pNext;                  // 0x00
    int nId;                                // 0x08
};

struct Iterator_14107D4E0
{
    Node_14107D4E0* pNode;                  // 0x00
    Node_14107D4E0** ppBucket;              // 0x08

    Iterator_14107D4E0() : pNode(nullptr) {}
    Iterator_14107D4E0(Node_14107D4E0** ppBegin, Node_14107D4E0** ppEnd)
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
    Node_14107D4E0** pBuckets;              // 0x08
    unsigned long long nSize;               // 0x10

    Iterator_14107D4E0 Begin()
    {
        Iterator_14107D4E0 it;
        if (pBuckets)
            it = Iterator_14107D4E0(pBuckets, pBuckets + nBucketCount);
        return it;
    }
};
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct Object_14107D4E0
{
    char pad000[0x2A8];
    D2BucketTable tIds;                     // 0x2A8
};
void sub_00000001410B93E0(Object_14107D4E0* pObject);   // 0x00000001410B93E0

// 0x000000014107D4E0
void sub_000000014107D4E0(void* pUnused, Object_14107D4E0* pObject)
{
    if (!pObject)
        return;
    while (pObject->tIds.nSize)
    {
        Iterator_14107D4E0 it = pObject->tIds.Begin();
        if (g_0000000141DCCFC0)
            g_0000000141DCCFC0->Unregister(it.pNode->nId);
    }
    Member_14006EFD0(&pObject->tIds);
    sub_00000001410B93E0(pObject);
    GetAllocator()->Free(pObject);
}
