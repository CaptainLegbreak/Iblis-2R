struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Registry_14064ACE0;
struct Control_140BBD210;
void sub_0000000140BBDAF0(Control_140BBD210* pRegistry, void* pEntry);   // 0x0000000140BBDAF0
extern Registry_14064ACE0* g_0000000141D0B5E0;   // 0x0000000141D0B5E0
extern char g_0000000141D0B5E8[];   // 0x0000000141D0B5E8

struct Object_1408522E0;
void sub_00000001408522E0(Object_1408522E0* pObject);   // 0x00000001408522E0

// Returns a block to the shared registry under its lock.
inline void FreeLocked_1408518C0(void* pMemory)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
    sub_0000000140BBDAF0((Control_140BBD210*)g_0000000141D0B5E0, pMemory);
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141D0B5E8);
}

// A hash node: the chain link, then the entry (destroyed out of line).
struct Node_1408518C0
{
    Node_1408518C0* pNext;                  // 0x00
    char tEntry[1];                         // 0x08

    ~Node_1408518C0() { sub_00000001408522E0((Object_1408522E0*)tEntry); }
};

// A chained hash table: its bucket count and bucket array.
struct Map_1408518C0
{
    unsigned long long nBuckets;            // 0x00
    Node_1408518C0** ppBuckets;             // 0x08
};

// Destroys every node and returns it to the shared registry, then returns the bucket array and forgets it.
// 0x00000001408518C0
void sub_00000001408518C0(Map_1408518C0* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1408518C0* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1408518C0* pNext = pNode->pNext;
                pNode->~Node_1408518C0();
                FreeLocked_1408518C0(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        FreeLocked_1408518C0(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
