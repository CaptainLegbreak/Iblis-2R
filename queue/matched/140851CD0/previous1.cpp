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
struct Buffer_140851CD0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140851CD0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// A hash node: the chain link, then the entry.
struct Node_140851CD0
{
    Node_140851CD0* pNext;   // 0x00
    Buffer_140851CD0 tBuffer08;   // 0x8
};

struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Registry_14064ACE0;
void sub_0000000140BBDAF0(Registry_14064ACE0* pRegistry, void* pEntry);   // 0x0000000140BBDAF0
extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

// Returns a block to the shared registry under its lock.
inline void FreeLocked_140851CD0(void* pMemory)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    sub_0000000140BBDAF0(g_0000000141D0B5E0, pMemory);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
}

// A chained hash table: its bucket count and bucket array.
struct Map_140851CD0
{
    unsigned long long nBuckets;   // 0x00
    Node_140851CD0** ppBuckets;      // 0x08
};

// Destroys every node and returns it to the shared registry, then returns the bucket array and forgets it.
// 0x0000000140851CD0
void sub_0000000140851CD0(Map_140851CD0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_140851CD0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_140851CD0* pNext = pNode->pNext;
                pNode->~Node_140851CD0();
                FreeLocked_140851CD0(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        FreeLocked_140851CD0(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
