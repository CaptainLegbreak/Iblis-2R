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

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

// A slot number; the shared invalid one means there is no free slot.
struct Index_140F1E470
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

inline void* Alloc_140F1E470(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Lock_140F1E470
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140F1E470(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140F1E470() { LeaveCriticalSection(pSection); }
};

// The numbers of the free slots, the next one to hand out last.
struct FreeSlots_140F1E470
{
    unsigned int nFree;                     // 0x00
    unsigned char aFree[256];                 // 0x04

    __forceinline Index_140F1E470 Pop()
    {
        --nFree;
        return Index_140F1E470{aFree[nFree]};
    }
};

struct Entry_140F1E470
{
    void* pVtable;                          // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0x9C];
};

struct Pool_140EC2880
{
    Pool_140EC2880* pNext;                 // 0x00
    CRITICAL_SECTION tSection;              // 0x08
    FreeSlots_140F1E470 tFreeSlots;        // 0x30
    Entry_140F1E470 aEntries[256];           // 0x138

    __forceinline Index_140F1E470 Pop()
    {
        if (!tFreeSlots.nFree)
            return (*(Index_140F1E470*)&g_0000000141C48F60);
        Lock_140F1E470 tLock(&tSection);
        return tFreeSlots.Pop();
    }
};
Pool_140EC2880* sub_0000000140EC2880(Pool_140EC2880* pThis);   // 0x0000000140EC2880

// A counted reference to an entry.
struct Ref_140F1E470
{
    Entry_140F1E470* pEntry;

    Ref_140F1E470(Entry_140F1E470* pTheEntry) : pEntry(pTheEntry)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140F1E470
{
    Ref_140F1E470 sub_0000000140F1E470(Pool_140EC2880* pFirst);
};

// Takes a free entry from the first pool in the chain that has one; when none has, links a new pool after the first.
// 0x0000000140F1E470
Ref_140F1E470 Allocator_140F1E470::sub_0000000140F1E470(Pool_140EC2880* pFirst)
{
    Pool_140EC2880* pPool = pFirst;
    do
    {
        Index_140F1E470 tIndex = pPool->Pop();
        if (tIndex.nValue != (*(Index_140F1E470*)&g_0000000141C48F60).nValue)
            return Ref_140F1E470(&pPool->aEntries[tIndex.nValue]);
        pPool = pPool->pNext;
    } while (pPool);
    void* pMemory = Alloc_140F1E470(sizeof(Pool_140EC2880), 0x80);
    if (!pMemory)
        return Ref_140F1E470(nullptr);
    pPool = sub_0000000140EC2880((Pool_140EC2880*)pMemory);
    if (!pPool)
        return Ref_140F1E470(nullptr);
    pPool->pNext = pFirst->pNext;
    pFirst->pNext = pPool;
    Index_140F1E470 tIndex = pPool->Pop();
    if (tIndex.nValue == (*(Index_140F1E470*)&g_0000000141C48F60).nValue)
        return Ref_140F1E470(nullptr);
    return Ref_140F1E470(&pPool->aEntries[tIndex.nValue]);
}
