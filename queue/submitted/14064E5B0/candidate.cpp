extern "C" long _InterlockedExchangeAdd(long volatile* p, long n);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14064E5B0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14064E5B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A counted reference that gives up a weak count.
struct Counts_14064E5B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    volatile long nUses;       // 0x08
    volatile long nWeaks;      // 0x0C
    void Release() { if (_InterlockedExchangeAdd(&nWeaks, -1) == 1) DeleteThis(); }
};
__forceinline void Rel(Counts_14064E5B0* p) { if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); }
struct WeakRef_14064E5B0
{
    Counts_14064E5B0* pCounts;

    ~WeakRef_14064E5B0() { Counts_14064E5B0* p = pCounts; if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); }
};

// A hash node: the chain link, then the entry.
struct Node_14064E5B0
{
    Node_14064E5B0* pNext;   // 0x00
    Buffer_14064E5B0 tBuffer08;   // 0x8
    char aPad20[0x10];
    char aPad30[0xC8 - 0x30];
    WeakRef_14064E5B0 tRef;       // 0xC8
};

// A chained hash table: its bucket count and bucket array.
struct Map_14064E5B0
{
    unsigned long long nBuckets;   // 0x00
    Node_14064E5B0** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x000000014064E5B0
void sub_000000014064E5B0(Map_14064E5B0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            struct { Node_14064E5B0* v; } h; h.v = pMap->ppBuckets[nBucket]; while (h.v) { Node_14064E5B0* pNext = h.v->pNext; h.v->~Node_14064E5B0(); sub_0000000140BB4BD0()->Free(h.v); h.v = pNext; }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140BB4BD0()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
