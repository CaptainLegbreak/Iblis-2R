// 0x0000000140EDEF20  takes an entry from this thread's pool (making the pool on first use), else from the shared pool under the lock
#include <new>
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

    Pool_140EDF150();   // 0x0000000140EDF150
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

typedef void* (*AllocHook_140EDEF20)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140EDEF20 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)

// Registered threads: their ids, each with its slot number by position.
struct ThreadEntry_140EDEF20
{
    unsigned long nThreadId;                // 0x00
    char unk0x04[0x18 - 0x04];
};
extern ThreadEntry_140EDEF20* g_0000000141E2A280;   // 0x0000000141E2A280
extern bool g_0000000141D70762;   // 0x0000000141D70762
extern int g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int ThreadSlot_140EDEF20()
{
    unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        ThreadEntry_140EDEF20* pEntries = g_0000000141E2A280;
        unsigned int i = 0;
        do
        {
            if (pEntries[i].nThreadId == nThreadId)
                return i;
        } while (++i < 0x80);
    }
    return g_0000000141D38140;
}

inline void* Alloc_140EDEF20(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}


struct Handle_140EDEF20
{
    void* pEntry;                           // 0x00
    ~Handle_140EDEF20();
};

struct Source_140EDF040
{
    Handle_140EDEF20 sub_0000000140EDF040(Pool_140EDF150* pPool);   // 0x0000000140EDF040
};

struct Pools_140EDEF20
{
    CRITICAL_SECTION tLock;                 // 0x00
    Pool_140EDF150 tShared;                 // 0x28
    Pool_140EDF150** ppThreadPools;         // 0x1180
    unsigned int nThreadPools;              // 0x1188
};

struct Guard_140EDEF20
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140EDEF20(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140EDEF20() { LeaveCriticalSection(pLock); }
};

struct Owner_140EDEF20
{
    char pad00[0xD8];
    Pools_140EDEF20* pPools;                // 0xD8

    Handle_140EDEF20 Acquire();
};

// 0x0000000140EDEF20
Handle_140EDEF20 Owner_140EDEF20::Acquire()
{
    Pools_140EDEF20* pAll = pPools;
    Source_140EDF040* pSource = (Source_140EDF040*)pAll;
    unsigned int nSlot = ThreadSlot_140EDEF20();
    if (nSlot < pAll->nThreadPools)
    {
        if (!pAll->ppThreadPools[nSlot])
        {
            void* pMemory = Alloc_140EDEF20(0x1158, 0x80);
            if (pMemory)
            {
                Pool_140EDF150* pPool = new (pMemory) Pool_140EDF150();
                pAll->ppThreadPools[nSlot] = pPool;
                if (!pPool)
                    goto Shared;
            }
            else
            {
                pAll->ppThreadPools[nSlot] = nullptr;
                goto Shared;
            }
        }
        return pSource->sub_0000000140EDF040(pAll->ppThreadPools[nSlot]);
    }
Shared:
    Guard_140EDEF20 tGuard(&pAll->tLock);
    return pSource->sub_0000000140EDF040(&pAll->tShared);
}
