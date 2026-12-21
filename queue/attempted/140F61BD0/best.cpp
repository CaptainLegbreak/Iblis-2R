#include <new>
#include <intrin.h>

typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)

extern unsigned int g_0000000141D38140;   // 0x0000000141D38140

inline void* Alloc_140F61BD0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Lock_140F45D30
{
    CRITICAL_SECTION tSection;
};

struct FreeList_140F45D30
{
    unsigned int nFree;                 // 0x00
    unsigned char aFree[128];           // 0x04
};

struct Entry_140F45D30
{
    void* pVtbl;                        // 0x00
    long volatile nRefs;                // 0x08
    char unk0x0C[0x84];
};

struct Pool_140F45D30
{
    Pool_140F45D30* pHead;              // 0x00
    Lock_140F45D30 tLock;               // 0x08
    FreeList_140F45D30 tFreeList;       // 0x30
    Entry_140F45D30 aEntries[128];      // 0xB8

    Pool_140F45D30();   // 0x0000000140F45D30

    __forceinline unsigned int Pop()
    {
        if (!tFreeList.nFree)
            return g_0000000141D38140;
        EnterCriticalSection(&tLock.tSection);
        --tFreeList.nFree;
        unsigned int nIndex = tFreeList.aFree[tFreeList.nFree];
        LeaveCriticalSection(&tLock.tSection);
        return nIndex;
    }
};

struct EntryRef_140F61BD0
{
    Entry_140F45D30* pEntry;

    EntryRef_140F61BD0(Entry_140F45D30* p) : pEntry(p)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140F61BD0
{
    EntryRef_140F61BD0 Allocate(Pool_140F45D30* pFirst);
};

// Takes a free entry from the first pool in the chain that has one, adding a new pool after the first when none has.
// 0x0000000140F61BD0
EntryRef_140F61BD0 Allocator_140F61BD0::Allocate(Pool_140F45D30* pFirst)
{
    Pool_140F45D30* pPool = pFirst;
    Entry_140F45D30* pEntry;
    do
    {
        unsigned int nIndex = pPool->Pop();
        if (nIndex != g_0000000141D38140)
        {
            pEntry = &pPool->aEntries[nIndex];
            goto found;
        }
        pPool = pPool->pHead;
    } while (pPool);
    {
        void* pMemory = Alloc_140F61BD0(sizeof(Pool_140F45D30), 0x80);
        if (!pMemory)
            return EntryRef_140F61BD0(nullptr);
        pPool = new (pMemory) Pool_140F45D30;
        if (!pPool)
            return EntryRef_140F61BD0(nullptr);
        pPool->pHead = pFirst->pHead;
        pFirst->pHead = pPool;
        unsigned int nIndex = pPool->Pop();
        if (nIndex == g_0000000141D38140)
            return EntryRef_140F61BD0(nullptr);
        pEntry = &pPool->aEntries[nIndex];
    }
found:
    return EntryRef_140F61BD0(pEntry);
}
