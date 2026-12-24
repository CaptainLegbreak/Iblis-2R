// Destroys a pooled object: releases every COM object its map's entries hold, hands the pending nodes back to the free
// list, returns the free list to the node pool, destroys the map and frees the object through the allocator.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1409D62D0;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Array_1409D62D0* sub_00000001409D62D0(Array_1409D62D0* d, const Array_1409D62D0* s);   // 0x00000001409D62D0

struct IUnknown_1409CF9A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned long Release();   // 0x10
};

// A list of COM objects; a copy owns new storage, and storage it owns is freed with it.
struct ComList_1409CF9A0
{
    IUnknown_1409CF9A0** ppData;            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ComList_1409CF9A0(const ComList_1409CF9A0& tOther)
    {
        sub_00000001409D62D0((Array_1409D62D0*)this, (const Array_1409D62D0*)&tOther);
    }
    ~ComList_1409CF9A0()
    {
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(ppData);
    }
    IUnknown_1409CF9A0** begin() const { return ppData; }
    IUnknown_1409CF9A0** end() const { return ppData + nCount; }
};

struct Entry_1409CF9A0
{
    unsigned long long nKey;                // 0x00
    ComList_1409CF9A0 tFirst;               // 0x08
    ComList_1409CF9A0 tSecond;              // 0x20
};

struct Node_1409E3A60
{
    Node_1409E3A60* pNext;                  // 0x00
    Entry_1409CF9A0 tEntry;                 // 0x08
};

struct Map_1409E3A60
{
    unsigned long long nBuckets;            // 0x00
    Node_1409E3A60** ppBuckets;             // 0x08

    struct Iterator
    {
        Node_1409E3A60** ppBucket;
        Node_1409E3A60** ppEnd;
        Node_1409E3A60* pNode;

        void Settle()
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
        Iterator& operator++()
        {
            if (pNode)
                pNode = pNode->pNext;
            Settle();
            return *this;
        }
        bool operator!=(const Iterator& tOther) const { return pNode != tOther.pNode; }
        Entry_1409CF9A0& operator*() const { return pNode->tEntry; }
    };
    Iterator begin()
    {
        Iterator t;
        t.pNode = nullptr;
        t.ppBucket = ppBuckets;
        if (ppBuckets)
        {
            t.pNode = *ppBuckets;
            t.ppEnd = ppBuckets + nBuckets;
            t.Settle();
        }
        return t;
    }
    Iterator end()
    {
        Iterator t;
        t.ppBucket = nullptr;
        t.ppEnd = nullptr;
        t.pNode = nullptr;
        return t;
    }
};
void sub_00000001409E3A60(Map_1409E3A60* pMap);   // 0x00000001409E3A60

struct PoolNode_1409CF9A0
{
    PoolNode_1409CF9A0* pNext;              // 0x00
};

struct NodePool_1409CF9A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};

struct Object_1409CF9A0
{
    char pad000[0x10];
    NodePool_1409CF9A0* pNodePool;          // 0x10
    PoolNode_1409CF9A0* pFree;              // 0x18
    PoolNode_1409CF9A0* pPending;           // 0x20
    Map_1409E3A60 tMap;                     // 0x28
};

struct Owner_1409CF9A0
{
    char pad000[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x10

    void sub_00000001409CF9A0(Object_1409CF9A0* pObject);
};

// 0x00000001409CF9A0
void Owner_1409CF9A0::sub_00000001409CF9A0(Object_1409CF9A0* pObject)
{
    if (!pObject)
        return;
    Map_1409E3A60* pMap = &pObject->tMap;
    for (Entry_1409CF9A0 tEntry : *pMap)
    {
        for (IUnknown_1409CF9A0* pObj : tEntry.tFirst)
            pObj->Release();
        for (IUnknown_1409CF9A0* pObj : tEntry.tSecond)
            pObj->Release();
    }
    while (PoolNode_1409CF9A0* pNode = pObject->pPending)
    {
        pObject->pPending = pNode->pNext;
        pNode->pNext = pObject->pFree;
        pObject->pFree = pNode;
    }
    while (PoolNode_1409CF9A0* pNode = pObject->pFree)
    {
        pObject->pFree = pNode->pNext;
        pObject->pNodePool->Free(pNode);
    }
    IAllocator_415AEB00* pAlloc = pAllocator;
    sub_00000001409E3A60(pMap);
    pAlloc->Free(pObject);
}
