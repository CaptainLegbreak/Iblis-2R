struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);

struct Registry_1405DB530;
struct Control_140B431C0;
void sub_0000000140B437E0(Control_140B431C0* pRegistry, void* pEntry);   // 0x0000000140B437E0
extern Registry_1405DB530* g_0000000141C1C410;   // 0x0000000141C1C410
extern _RTL_SRWLOCK g_0000000141C1C418;   // 0x0000000141C1C418

struct Object_1407E1130;
void sub_00000001407E1130(Object_1407E1130* pObject);   // 0x00000001407E1130

// Returns a block to the shared registry under its lock.
inline void FreeLocked_1407E0710(void* pMemory)
{
    AcquireSRWLockExclusive(&g_0000000141C1C418);
    sub_0000000140B437E0((Control_140B431C0*)g_0000000141C1C410, pMemory);
    ReleaseSRWLockExclusive(&g_0000000141C1C418);
}

// A hash node: the chain link, then the entry (destroyed out of line).
struct Node_1407E0710
{
    Node_1407E0710* pNext;                  // 0x00
    char tEntry[1];                         // 0x08

    ~Node_1407E0710() { sub_00000001407E1130((Object_1407E1130*)tEntry); }
};

// A chained hash table: its bucket count and bucket array.
struct Map_1407E0710
{
    unsigned long long nBuckets;            // 0x00
    Node_1407E0710** ppBuckets;             // 0x08
};

// Destroys every node and returns it to the shared registry, then returns the bucket array and forgets it.
// 0x00000001407E0710
void sub_00000001407E0710(Map_1407E0710* pMap)
{
    if (pMap->ppBuckets != nullptr)
    {
        for (unsigned long long nBucket = 0; nBucket < pMap->nBuckets; ++nBucket)
        {
            for (Node_1407E0710* pNode = pMap->ppBuckets[nBucket]; pNode != nullptr; )
            {
                Node_1407E0710* pNext = pNode->pNext;
                pNode->~Node_1407E0710();
                FreeLocked_1407E0710(pNode);
                pNode = pNext;
            }
        }
        void* pBuckets = pMap->ppBuckets;
        FreeLocked_1407E0710(pBuckets);
        pMap->ppBuckets = nullptr;
    }
}
