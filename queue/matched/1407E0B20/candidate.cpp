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
struct Buffer_1407E0B20
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1407E0B20()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_1407E0B20
{
    Node_1407E0B20* pNext;   // 0x00
    Buffer_1407E0B20 tBuffer08;   // 0x8
};

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Registry_1405DB530;
void sub_0000000140B437E0(Registry_1405DB530* pRegistry, void* pEntry);   // 0x0000000140B437E0
extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

// Returns a block to the shared registry under its lock.
inline void FreeLocked_1407E0B20(void* pMemory)
{
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    sub_0000000140B437E0(g_0000000141C1C410, pMemory);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
}

// A chained hash table: its bucket count and bucket array.
struct Map_1407E0B20
{
    unsigned long long nBuckets;   // 0x00
    Node_1407E0B20** ppBuckets;      // 0x08
};

// Destroys every node and returns it to the shared registry, then returns the bucket array and forgets it.
// 0x00000001407E0B20
void sub_00000001407E0B20(Map_1407E0B20* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1407E0B20* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1407E0B20* pNext = pNode->pNext;
                pNode->~Node_1407E0B20();
                FreeLocked_1407E0B20(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        FreeLocked_1407E0B20(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
