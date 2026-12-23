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
struct Index_140F62140
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int: only as one does the compiler keep the original's registers

inline void* Alloc_140F62140(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Lock_140F62140
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140F62140(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140F62140() { LeaveCriticalSection(pSection); }
};

// The numbers of the free slots, the next one to hand out last.
struct FreeSlots_140F62140
{
    unsigned int nFree;                     // 0x00
    unsigned char aFree[128];                 // 0x04

    __forceinline Index_140F62140 Pop()
    {
        --nFree;
        return Index_140F62140{aFree[nFree]};
    }
};

struct Entry_140F62140
{
    void* pVtable;                          // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0x94];
};

struct Pool_140F46810
{
    Pool_140F46810* pHead;                 // 0x00
    CRITICAL_SECTION tSection;              // 0x08
    FreeSlots_140F62140 tFreeSlots;        // 0x30
    Entry_140F62140 aEntries[128];           // 0xB8

    __forceinline Index_140F62140 Pop()
    {
        if (!tFreeSlots.nFree)
            return (*(Index_140F62140*)&g_0000000141D38140);
        Lock_140F62140 tLock(&tSection);
        return tFreeSlots.Pop();
    }
};
Pool_140F46810* sub_0000000140F46810(Pool_140F46810* pThis);   // 0x0000000140F46810

// A counted reference to an entry.
struct Ref_140F62140
{
    Entry_140F62140* pEntry;

    Ref_140F62140(Entry_140F62140* pTheEntry) : pEntry(pTheEntry)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140F62140
{
    Ref_140F62140 sub_0000000140F62140(Pool_140F46810* pFirst);
};

// Takes a free entry from the first pool in the chain that has one; when none has, links a new pool after the first.
// 0x0000000140F62140
Ref_140F62140 Allocator_140F62140::sub_0000000140F62140(Pool_140F46810* pFirst)
{
    Pool_140F46810* pPool = pFirst;
    do
    {
        Index_140F62140 tIndex = pPool->Pop();
        if (tIndex.nValue != (*(Index_140F62140*)&g_0000000141D38140).nValue)
            return Ref_140F62140(&pPool->aEntries[tIndex.nValue]);
        pPool = pPool->pHead;
    } while (pPool);
    void* pMemory = Alloc_140F62140(sizeof(Pool_140F46810), 0x80);
    if (!pMemory)
        return Ref_140F62140(nullptr);
    pPool = sub_0000000140F46810((Pool_140F46810*)pMemory);
    if (!pPool)
        return Ref_140F62140(nullptr);
    pPool->pHead = pFirst->pHead;
    pFirst->pHead = pPool;
    Index_140F62140 tIndex = pPool->Pop();
    if (tIndex.nValue == (*(Index_140F62140*)&g_0000000141D38140).nValue)
        return Ref_140F62140(nullptr);
    return Ref_140F62140(&pPool->aEntries[tIndex.nValue]);
}
