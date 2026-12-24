typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION* lpCriticalSection, unsigned long dwSpinCount);

struct Lock_140E5AE80
{
    CRITICAL_SECTION tSection;

    Lock_140E5AE80()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 32);
    }
};

struct FreeList_140E5AE80
{
    int nFree;                          // 0x00
    unsigned char aFree[32];            // 0x04

    FreeList_140E5AE80() : nFree(32) {}
};

struct Object_140E5AF20
{
    char unk0x00[0x50];

    Object_140E5AF20();   // 0x0000000140E5AF20
};

struct Entry_140E5AE80
{
    Object_140E5AF20 tObject;           // 0x00
    FreeList_140E5AE80* pFreeList;      // 0x50
    unsigned int nIndex;                // 0x58
    char unk0x5C[0x2C];
};

struct Pool_140E5AE80
{
    void* pHead;                        // 0x00
    Lock_140E5AE80 tLock;               // 0x08
    FreeList_140E5AE80 tFreeList;       // 0x30
    Entry_140E5AE80 aEntries[32];       // 0x58

    Pool_140E5AE80();
};

// A pool of 32 entries guarded by a critical section: every entry starts free, knows its index and points back at the
// free list.
// 0x0000000140E5AE80
Pool_140E5AE80::Pool_140E5AE80() : pHead(nullptr)
{
    for (unsigned int i = 0; i < 32; ++i)
    {
        tFreeList.aFree[i] = (unsigned char)i;
        aEntries[i].pFreeList = &tFreeList;
        aEntries[i].nIndex = i;
    }
}
