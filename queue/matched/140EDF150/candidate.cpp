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

struct Lock_140EDF150
{
    CRITICAL_SECTION tSection;

    Lock_140EDF150()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 32);
    }
};

struct FreeList_140EDF150
{
    int nFree;                          // 0x00
    unsigned char aFree[32];            // 0x04

    FreeList_140EDF150() : nFree(32) {}
};

struct Object_140EDF1F0
{
    char unk0x00[0x50];

    Object_140EDF1F0();   // 0x0000000140EDF1F0
};

struct Entry_140EDF150
{
    Object_140EDF1F0 tObject;           // 0x00
    FreeList_140EDF150* pFreeList;      // 0x50
    unsigned int nIndex;                // 0x58
    char unk0x5C[0x2C];
};

struct Pool_140EDF150
{
    void* pHead;                        // 0x00
    Lock_140EDF150 tLock;               // 0x08
    FreeList_140EDF150 tFreeList;       // 0x30
    Entry_140EDF150 aEntries[32];       // 0x58

    Pool_140EDF150();
};

// A pool of 32 entries guarded by a critical section: every entry starts free, knows its index and points back at the
// free list.
// 0x0000000140EDF150
Pool_140EDF150::Pool_140EDF150() : pHead(nullptr)
{
    for (unsigned int i = 0; i < 32; ++i)
    {
        tFreeList.aFree[i] = (unsigned char)i;
        aEntries[i].pFreeList = &tFreeList;
        aEntries[i].nIndex = i;
    }
}
