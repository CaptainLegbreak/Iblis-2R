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
struct Index_140EDE3D0
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int: only as one does the compiler keep the original's registers

inline void* Alloc_140EDE3D0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Lock_140EDE3D0
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140EDE3D0(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140EDE3D0() { LeaveCriticalSection(pSection); }
};

// The numbers of the free slots, the next one to hand out last.
struct FreeSlots_140EDE3D0
{
    unsigned int nFree;                     // 0x00
    unsigned char aFree[16];                  // 0x04

    __forceinline Index_140EDE3D0 Pop()
    {
        --nFree;
        return Index_140EDE3D0{aFree[nFree]};
    }
};

struct Entry_140EDE3D0
{
    void* pVtable;                          // 0x00
    long volatile nRefs;                    // 0x08
    char pad0C[0x74];
};

struct Pool_140EDE4E0
{
    Pool_140EDE4E0* pHead;                 // 0x00
    CRITICAL_SECTION tSection;              // 0x08
    FreeSlots_140EDE3D0 tFreeSlots;        // 0x30
    Entry_140EDE3D0 aEntries[16];            // 0x48

    __forceinline Index_140EDE3D0 Pop()
    {
        if (!tFreeSlots.nFree)
            return (*(Index_140EDE3D0*)&g_0000000141D38140);
        Lock_140EDE3D0 tLock(&tSection);
        return tFreeSlots.Pop();
    }
};
Pool_140EDE4E0* sub_0000000140EDE4E0(Pool_140EDE4E0* pThis);   // 0x0000000140EDE4E0

// A counted reference to an entry.
struct Ref_140EDE3D0
{
    Entry_140EDE3D0* pEntry;

    Ref_140EDE3D0(Entry_140EDE3D0* pTheEntry) : pEntry(pTheEntry)
    {
        if (pEntry)
            _InterlockedIncrement(&pEntry->nRefs);
    }
};

struct Allocator_140EDE3D0
{
    Ref_140EDE3D0 sub_0000000140EDE3D0(Pool_140EDE4E0* pFirst);
};

// Takes a free entry from the first pool in the chain that has one; when none has, links a new pool after the first.
// 0x0000000140EDE3D0
Ref_140EDE3D0 Allocator_140EDE3D0::sub_0000000140EDE3D0(Pool_140EDE4E0* pFirst)
{
    Pool_140EDE4E0* pPool = pFirst;
    do
    {
        Index_140EDE3D0 tIndex = pPool->Pop();
        if (tIndex.nValue != (*(Index_140EDE3D0*)&g_0000000141D38140).nValue)
            return Ref_140EDE3D0(&pPool->aEntries[tIndex.nValue]);
        pPool = pPool->pHead;
    } while (pPool);
    void* pMemory = Alloc_140EDE3D0(sizeof(Pool_140EDE4E0), 0x80);
    if (!pMemory)
        return Ref_140EDE3D0(nullptr);
    pPool = sub_0000000140EDE4E0((Pool_140EDE4E0*)pMemory);
    if (!pPool)
        return Ref_140EDE3D0(nullptr);
    pPool->pHead = pFirst->pHead;
    pFirst->pHead = pPool;
    Index_140EDE3D0 tIndex = pPool->Pop();
    if (tIndex.nValue == (*(Index_140EDE3D0*)&g_0000000141D38140).nValue)
        return Ref_140EDE3D0(nullptr);
    return Ref_140EDE3D0(&pPool->aEntries[tIndex.nValue]);
}
