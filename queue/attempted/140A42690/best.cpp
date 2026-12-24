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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_140A48FC0;
// non-original: noalias, link-time code generation knew what this callee does with the memory it is given
__declspec(noalias) Array_140A48FC0* sub_0000000140A48FC0(Array_140A48FC0* d, const Array_140A48FC0* s);   // 0x0000000140A48FC0

struct IUnknown_140A42690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned long Release();   // 0x10
};

// A list of COM objects; a copy owns new storage, and storage it owns is freed with it.
struct ComList_140A42690
{
    IUnknown_140A42690** ppData;            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    ComList_140A42690(const ComList_140A42690& tOther)
    {
        sub_0000000140A48FC0((Array_140A48FC0*)this, (const Array_140A48FC0*)&tOther);
    }
    ~ComList_140A42690()
    {
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(ppData);
    }
    IUnknown_140A42690** begin() const { return ppData; }
    IUnknown_140A42690** end() const { return ppData + nCount; }
};

struct Entry_140A42690
{
    unsigned long long nKey;                // 0x00
    ComList_140A42690 tFirst;               // 0x08
    ComList_140A42690 tSecond;              // 0x20
};

struct Node_140A56750
{
    Node_140A56750* pNext;                  // 0x00
    Entry_140A42690 tEntry;                 // 0x08
};

struct Map_140A56750
{
    unsigned long long nBuckets;            // 0x00
    Node_140A56750** ppBuckets;             // 0x08

    struct Iterator
    {
        Node_140A56750** ppBucket;
        Node_140A56750** ppEnd;
        Node_140A56750* pNode;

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
        Entry_140A42690& operator*() const { return pNode->tEntry; }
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
void sub_0000000140A56750(Map_140A56750* pMap);   // 0x0000000140A56750

struct PoolNode_140A42690
{
    PoolNode_140A42690* pNext;              // 0x00
};

struct NodePool_140A42690
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};

struct Object_140A42690
{
    char pad000[0x10];
    NodePool_140A42690* pNodePool;          // 0x10
    PoolNode_140A42690* pFree;              // 0x18
    PoolNode_140A42690* pPending;           // 0x20
    Map_140A56750 tMap;                     // 0x28
};

struct Owner_140A42690
{
    char pad000[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x10

    void sub_0000000140A42690(Object_140A42690* pObject);
};

// 0x0000000140A42690
void Owner_140A42690::sub_0000000140A42690(Object_140A42690* pObject)
{
    if (!pObject)
        return;
    Map_140A56750* pMap = &pObject->tMap;
    for (Entry_140A42690 tEntry : *pMap)
    {
        for (IUnknown_140A42690* pObj : tEntry.tFirst)
            pObj->Release();
        for (IUnknown_140A42690* pObj : tEntry.tSecond)
            pObj->Release();
    }
    while (PoolNode_140A42690* pNode = pObject->pPending)
    {
        pObject->pPending = pNode->pNext;
        pNode->pNext = pObject->pFree;
        pObject->pFree = pNode;
    }
    while (PoolNode_140A42690* pNode = pObject->pFree)
    {
        pObject->pFree = pNode->pNext;
        pObject->pNodePool->Free(pNode);
    }
    IAllocator_415AEB00* pAlloc = pAllocator;
    sub_0000000140A56750(pMap);
    pAlloc->Free(pObject);
}
