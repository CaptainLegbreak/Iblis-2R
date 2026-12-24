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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1405DEC90
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1405DEC90()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A counted reference that gives up a weak count.
struct Counts_1405DEC90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    volatile long nUses;       // 0x08
    volatile long nWeaks;      // 0x0C
    void Release() { if (_InterlockedExchangeAdd(&nWeaks, -1) == 1) DeleteThis(); }
};
__forceinline void Rel(Counts_1405DEC90* p) { if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); }
struct WeakRef_1405DEC90
{
    Counts_1405DEC90* pCounts;

    ~WeakRef_1405DEC90() { Counts_1405DEC90* p = pCounts; if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); }
};

// A hash node: the chain link, then the entry.
struct Node_1405DEC90
{
    Node_1405DEC90* pNext;   // 0x00
    Buffer_1405DEC90 tBuffer08;   // 0x8
    char aPad20[0x10];
    char aPad30[0xC8 - 0x30];
    WeakRef_1405DEC90 tRef;       // 0xC8
};

// A chained hash table: its bucket count and bucket array.
struct Map_1405DEC90
{
    unsigned long long nBuckets;   // 0x00
    Node_1405DEC90** ppBuckets;      // 0x08
};

// Destroys and frees every node, then frees the bucket array and forgets it.
// 0x00000001405DEC90
void sub_00000001405DEC90(Map_1405DEC90* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            struct { Node_1405DEC90* v; } h; h.v = pMap->ppBuckets[nBucket]; while (h.v) { Node_1405DEC90* pNext = h.v->pNext; h.v->~Node_1405DEC90(); sub_0000000140B3AC60()->Free(h.v); h.v = pNext; }
        }
        void* pBuckets = pMap->ppBuckets;
        sub_0000000140B3AC60()->Free(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
