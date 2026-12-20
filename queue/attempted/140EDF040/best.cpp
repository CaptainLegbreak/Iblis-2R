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

inline void* Alloc_140EDF040(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Lock_140EDF150
{
    CRITICAL_SECTION tSection;
};

struct FreeList_140EDF150
{
    unsigned int nFree;                 // 0x00
    unsigned char aFree[32];            // 0x04
};

struct Entry_140EDF150
{
    void* pVtbl;                        // 0x00
    long volatile nRefs;                // 0x08
    char unk0x0C[0x7C];
};

struct Pool_140EDF150
{
    Pool_140EDF150* pHead;              // 0x00
    Lock_140EDF150 tLock;               // 0x08
    FreeList_140EDF150 tFreeList;       // 0x30
    Entry_140EDF150 aEntries[32];       // 0x58

    Pool_140EDF150();   // 0x0000000140EDF150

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

struct EntryRef_140EDF040
{
    Entry_140EDF150* pEntry;

    EntryRef_140EDF040(Entry_140EDF150* p) : pEntry(p)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140EDF040
{
    EntryRef_140EDF040 Allocate(Pool_140EDF150* pFirst);
};

// Takes a free entry from the first pool in the chain that has one, adding a new pool after the first when none has.
// 0x0000000140EDF040
EntryRef_140EDF040 Allocator_140EDF040::Allocate(Pool_140EDF150* pFirst)
{
    Pool_140EDF150* pPool = pFirst;
    unsigned int nIndex;
    do
    {
        nIndex = pPool->Pop();
        if (nIndex != g_0000000141D38140)
            goto found;
        pPool = pPool->pHead;
    } while (pPool);
    {
        void* pMemory = Alloc_140EDF040(sizeof(Pool_140EDF150), 0x80);
        if (!pMemory)
            return EntryRef_140EDF040(nullptr);
        pPool = new (pMemory) Pool_140EDF150;
        if (!pPool)
            return EntryRef_140EDF040(nullptr);
        pPool->pHead = pFirst->pHead;
        pFirst->pHead = pPool;
        nIndex = pPool->Pop();
        if (nIndex == g_0000000141D38140)
            return EntryRef_140EDF040(nullptr);
    }
found:
    return EntryRef_140EDF040(&pPool->aEntries[nIndex]);
}
