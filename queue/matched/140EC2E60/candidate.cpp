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

struct Lock_140EC2E60
{
    CRITICAL_SECTION tSection;

    Lock_140EC2E60()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 32);
    }
};

struct FreeList_140EC2E60
{
    int nFree;                          // 0x00
    unsigned char aFree[32];            // 0x04

    FreeList_140EC2E60() : nFree(32) {}
};

struct Object_140EC3A90
{
    char unk0x00[0x50];

    Object_140EC3A90();   // 0x0000000140EC3A90
};

struct Entry_140EC2E60
{
    Object_140EC3A90 tObject;           // 0x00
    FreeList_140EC2E60* pFreeList;      // 0x50
    unsigned int nIndex;                // 0x58
    char unk0x5C[0x13C];
};

struct Pool_140EC2E60
{
    void* pHead;                        // 0x00
    Lock_140EC2E60 tLock;               // 0x08
    FreeList_140EC2E60 tFreeList;       // 0x30
    Entry_140EC2E60 aEntries[32];       // 0x58

    Pool_140EC2E60();
};

// A pool of 32 entries guarded by a critical section: every entry starts free, knows its index and points back at the
// free list.
// 0x0000000140EC2E60
Pool_140EC2E60::Pool_140EC2E60() : pHead(nullptr)
{
    for (unsigned int i = 0; i < 32; ++i)
    {
        tFreeList.aFree[i] = (unsigned char)i;
        aEntries[i].pFreeList = &tFreeList;
        aEntries[i].nIndex = i;
    }
}
