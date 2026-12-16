struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140663DD0(char* pThis);   // 0x0000000140663DD0
// iblis: differs only the object is passed here; other units guess three more parameters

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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator_1406D4E10()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The object a node owns; its destructor is out of line.
struct Owned_1406D4E10
{
    unsigned long long nFirst;

    ~Owned_1406D4E10()
    {
        sub_0000000140663DD0((char*)this);
    }
};

// Owns one object: destroys it and returns its memory to the default allocator.
struct OwnedPtr_1406D4E10
{
    Owned_1406D4E10* pObject;

    ~OwnedPtr_1406D4E10()
    {
        Owned_1406D4E10* pOwned = pObject;
        if (pOwned)
        {
            pOwned->~Owned_1406D4E10();
            GetAllocator_1406D4E10()->Free(pOwned);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1406D4E10
{
    Node_1406D4E10* pNext;   // 0x00
    char aPad08[0x8];
    OwnedPtr_1406D4E10 tOwned;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_1406D4E10
{
    unsigned long long nBuckets;   // 0x00
    Node_1406D4E10** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001406D4E10
void sub_00000001406D4E10(Map_1406D4E10* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1406D4E10* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1406D4E10* pNext = pNode->pNext;
                pNode->~Node_1406D4E10();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
