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
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

// A slot number; the shared invalid one means there is no free slot.
struct Index_140EE3170
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int: only as one does the compiler keep the original's registers

inline void* Alloc_140EE3170(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Lock_140EE3170
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140EE3170(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140EE3170() { LeaveCriticalSection(pSection); }
};

// The numbers of the free slots, the next one to hand out last.
struct FreeSlots_140EE3170
{
    unsigned int nFree;                     // 0x00
    unsigned char aFree[64];                  // 0x04

    __forceinline Index_140EE3170 Pop()
    {
        --nFree;
        return Index_140EE3170{aFree[nFree]};
    }
};

struct Entry_140EE3170
{
    void* pVtable;                          // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0xAC];
};

struct Pool_140EE3280
{
    Pool_140EE3280* pHead;                 // 0x00
    CRITICAL_SECTION tSection;              // 0x08
    FreeSlots_140EE3170 tFreeSlots;        // 0x30
    Entry_140EE3170 aEntries[64];            // 0x78

    __forceinline Index_140EE3170 Pop()
    {
        if (!tFreeSlots.nFree)
            return (*(Index_140EE3170*)&g_0000000141D38140);
        Lock_140EE3170 tLock(&tSection);
        return tFreeSlots.Pop();
    }
};
Pool_140EE3280* sub_0000000140EE3280(Pool_140EE3280* pThis);   // 0x0000000140EE3280

// A counted reference to an entry.
struct Ref_140EE3170
{
    Entry_140EE3170* pEntry;

    Ref_140EE3170(Entry_140EE3170* pTheEntry) : pEntry(pTheEntry)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140EE3170
{
    Ref_140EE3170 sub_0000000140EE3170(Pool_140EE3280* pFirst);
};

// Takes a free entry from the first pool in the chain that has one; when none has, links a new pool after the first.
// 0x0000000140EE3170
Ref_140EE3170 Allocator_140EE3170::sub_0000000140EE3170(Pool_140EE3280* pFirst)
{
    Pool_140EE3280* pPool = pFirst;
    do
    {
        Index_140EE3170 tIndex = pPool->Pop();
        if (tIndex.nValue != (*(Index_140EE3170*)&g_0000000141D38140).nValue)
            return Ref_140EE3170(&pPool->aEntries[tIndex.nValue]);
        pPool = pPool->pHead;
    } while (pPool);
    void* pMemory = Alloc_140EE3170(sizeof(Pool_140EE3280), 0x80);
    if (!pMemory)
        return Ref_140EE3170(nullptr);
    pPool = sub_0000000140EE3280((Pool_140EE3280*)pMemory);
    if (!pPool)
        return Ref_140EE3170(nullptr);
    pPool->pHead = pFirst->pHead;
    pFirst->pHead = pPool;
    Index_140EE3170 tIndex = pPool->Pop();
    if (tIndex.nValue == (*(Index_140EE3170*)&g_0000000141D38140).nValue)
        return Ref_140EE3170(nullptr);
    return Ref_140EE3170(&pPool->aEntries[tIndex.nValue]);
}
