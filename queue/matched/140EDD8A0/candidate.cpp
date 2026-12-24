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
struct Index_140EDD8A0
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

inline void* Alloc_140EDD8A0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Lock_140EDD8A0
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140EDD8A0(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140EDD8A0() { LeaveCriticalSection(pSection); }
};

// The numbers of the free slots, the next one to hand out last.
struct FreeSlots_140EDD8A0
{
    unsigned int nFree;                     // 0x00
    unsigned char aFree[128];                 // 0x04

    __forceinline Index_140EDD8A0 Pop()
    {
        --nFree;
        return Index_140EDD8A0{aFree[nFree]};
    }
};

struct Entry_140EDD8A0
{
    void* pVtable;                          // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0x84];
};

struct Pool_140EC1A00
{
    Pool_140EC1A00* pHead;                 // 0x00
    CRITICAL_SECTION tSection;              // 0x08
    FreeSlots_140EDD8A0 tFreeSlots;        // 0x30
    Entry_140EDD8A0 aEntries[128];           // 0xB8

    __forceinline Index_140EDD8A0 Pop()
    {
        if (!tFreeSlots.nFree)
            return (*(Index_140EDD8A0*)&g_0000000141C48F60);
        Lock_140EDD8A0 tLock(&tSection);
        return tFreeSlots.Pop();
    }
};
Pool_140EC1A00* sub_0000000140EC1A00(Pool_140EC1A00* pThis);   // 0x0000000140EC1A00

// A counted reference to an entry.
struct Ref_140EDD8A0
{
    Entry_140EDD8A0* pEntry;

    Ref_140EDD8A0(Entry_140EDD8A0* pTheEntry) : pEntry(pTheEntry)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140EDD8A0
{
    Ref_140EDD8A0 sub_0000000140EDD8A0(Pool_140EC1A00* pFirst);
};

// Takes a free entry from the first pool in the chain that has one; when none has, links a new pool after the first.
// 0x0000000140EDD8A0
Ref_140EDD8A0 Allocator_140EDD8A0::sub_0000000140EDD8A0(Pool_140EC1A00* pFirst)
{
    Pool_140EC1A00* pPool = pFirst;
    do
    {
        Index_140EDD8A0 tIndex = pPool->Pop();
        if (tIndex.nValue != (*(Index_140EDD8A0*)&g_0000000141C48F60).nValue)
            return Ref_140EDD8A0(&pPool->aEntries[tIndex.nValue]);
        pPool = pPool->pHead;
    } while (pPool);
    void* pMemory = Alloc_140EDD8A0(sizeof(Pool_140EC1A00), 0x80);
    if (!pMemory)
        return Ref_140EDD8A0(nullptr);
    pPool = sub_0000000140EC1A00((Pool_140EC1A00*)pMemory);
    if (!pPool)
        return Ref_140EDD8A0(nullptr);
    pPool->pHead = pFirst->pHead;
    pFirst->pHead = pPool;
    Index_140EDD8A0 tIndex = pPool->Pop();
    if (tIndex.nValue == (*(Index_140EDD8A0*)&g_0000000141C48F60).nValue)
        return Ref_140EDD8A0(nullptr);
    return Ref_140EDD8A0(&pPool->aEntries[tIndex.nValue]);
}
