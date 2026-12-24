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
struct Index_140EC47C0
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

inline void* Alloc_140EC47C0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Lock_140EC47C0
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140EC47C0(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140EC47C0() { LeaveCriticalSection(pSection); }
};

// The numbers of the free slots, the next one to hand out last.
struct FreeSlots_140EC47C0
{
    unsigned int nFree;                     // 0x00
    unsigned char aFree[32];                  // 0x04

    __forceinline Index_140EC47C0 Pop()
    {
        --nFree;
        return Index_140EC47C0{aFree[nFree]};
    }
};

struct Entry_140EC47C0
{
    void* pVtable;                          // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0x18C];
};

struct Pool_140EC2E60
{
    Pool_140EC2E60* pHead;                 // 0x00
    CRITICAL_SECTION tSection;              // 0x08
    FreeSlots_140EC47C0 tFreeSlots;        // 0x30
    Entry_140EC47C0 aEntries[32];            // 0x58
    Pool_140EC2E60();   // 0x0000000140EC2E60
    __forceinline Index_140EC47C0 Pop()
    {
        if (!tFreeSlots.nFree)
            return (*(Index_140EC47C0*)&g_0000000141C48F60);
        Lock_140EC47C0 tLock(&tSection);
        return tFreeSlots.Pop();
    }
};

// A counted reference to an entry.
struct Ref_140EC47C0
{
    Entry_140EC47C0* pEntry;

    Ref_140EC47C0(Entry_140EC47C0* pTheEntry) : pEntry(pTheEntry)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140EC47C0
{
    Ref_140EC47C0 sub_0000000140EC47C0(Pool_140EC2E60* pFirst);
};

// Takes a free entry from the first pool in the chain that has one; when none has, links a new pool after the first.
// 0x0000000140EC47C0
Ref_140EC47C0 Allocator_140EC47C0::sub_0000000140EC47C0(Pool_140EC2E60* pFirst)
{
    Pool_140EC2E60* pPool = pFirst;
    do
    {
        Index_140EC47C0 tIndex = pPool->Pop();
        if (tIndex.nValue != (*(Index_140EC47C0*)&g_0000000141C48F60).nValue)
            return Ref_140EC47C0(&pPool->aEntries[tIndex.nValue]);
        pPool = pPool->pHead;
    } while (pPool);
    void* pMemory = Alloc_140EC47C0(sizeof(Pool_140EC2E60), 0x80);
    if (!pMemory)
        return Ref_140EC47C0(nullptr);
    pPool = new (pMemory) Pool_140EC2E60;
    if (!pPool)
        return Ref_140EC47C0(nullptr);
    pPool->pHead = pFirst->pHead;
    pFirst->pHead = pPool;
    Index_140EC47C0 tIndex = pPool->Pop();
    if (tIndex.nValue == (*(Index_140EC47C0*)&g_0000000141C48F60).nValue)
        return Ref_140EC47C0(nullptr);
    return Ref_140EC47C0(&pPool->aEntries[tIndex.nValue]);
}
