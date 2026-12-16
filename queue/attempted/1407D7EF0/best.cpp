struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct DynArray;
struct Array_1407D8200;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
void sub_00000001407D8200(Array_1407D8200* pArray);   // 0x00000001407D8200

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
inline IAllocator* GetAllocator_1407D7EF0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

// The object a node owns: two arrays, the second at 0x18.
struct Owned_1407D7EF0
{
    unsigned char abFirst[0x18];   // 0x00
    unsigned char abSecond[0x18];  // 0x18

    ~Owned_1407D7EF0()
    {
        sub_000000014005CC30((DynArray*)abSecond);
        sub_00000001407D8200((Array_1407D8200*)abFirst);
    }
};

// Owns one object: destroys it and returns its memory to the default allocator.
struct OwnedPtr_1407D7EF0
{
    Owned_1407D7EF0* pObject;

    ~OwnedPtr_1407D7EF0()
    {
        Owned_1407D7EF0* pOwned = pObject;
        if (pOwned)
        {
            pOwned->~Owned_1407D7EF0();
            GetAllocator_1407D7EF0()->Free(pOwned);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1407D7EF0
{
    Node_1407D7EF0* pNext;   // 0x00
    char aPad08[0x8];
    OwnedPtr_1407D7EF0 tOwned;   // 0x10
};

// A chained hash table: its bucket count and bucket array.
struct Map_1407D7EF0
{
    unsigned long long nBuckets;   // 0x00
    Node_1407D7EF0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001407D7EF0
void sub_00000001407D7EF0(Map_1407D7EF0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1407D7EF0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1407D7EF0* pNext = pNode->pNext;
                pNode->~Node_1407D7EF0();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
