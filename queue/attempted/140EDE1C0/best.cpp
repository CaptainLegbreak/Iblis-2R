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

typedef unsigned long long size_t;

struct Object_140EDE730;
Object_140EDE730* sub_0000000140EDE730(Object_140EDE730* pThis);   // 0x0000000140EDE730

struct Slot_140EDE4E0
{
    char pad00[0x50];
    unsigned int* pOwner;           // 0x50; the pool's free count, which heads its free list
    unsigned int nIndex;            // 0x58
    char pad5C[0x80 - 0x5C];

    Slot_140EDE4E0()
    {
        sub_0000000140EDE730(reinterpret_cast<Object_140EDE730*>(this));
    }
};

struct Lock_140EDE4E0
{
    CRITICAL_SECTION tSection;

    Lock_140EDE4E0()
    {
        InitializeCriticalSectionAndSpinCount(&tSection, 0x20);
    }
};

struct Pool_140EDE4E0
{
    void* pHead;                    // 0x00
    Lock_140EDE4E0 tLock;                // 0x08
    unsigned int nFree;             // 0x30
    unsigned char aFree[16];         // 0x34
    Slot_140EDE4E0 aSlots[16];            // 0x48

    Pool_140EDE4E0() : pHead(nullptr), nFree(16)
    {
        for (unsigned int i = 0; i < 16; ++i)
        {
            aFree[i] = (unsigned char)i;
            aSlots[i].pOwner = &nFree;
            aSlots[i].nIndex = i;
        }
    }
};

// Constructor: an empty head, a lock with a spin count of 32, and 16 free slots numbered in order.
Pool_140EDE4E0* sub_0000000140EDE4E0(Pool_140EDE4E0* pThis);   // 0x0000000140EDE4E0

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

typedef void* (*AllocHook_140EDE1C0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140EDE1C0 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)

// Registered threads: their ids, each with its slot number by position.
struct ThreadEntry_140EDE1C0
{
    unsigned long nThreadId;                // 0x00
    char unk0x04[0x18 - 0x04];
};
extern ThreadEntry_140EDE1C0* g_0000000141E2A280;   // 0x0000000141E2A280
extern bool g_0000000141D70762;   // 0x0000000141D70762
extern int g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int ThreadSlot_140EDE1C0()
{
    unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        for (unsigned int i = 0; i < 0x80; ++i)
        {
            if (g_0000000141E2A280[i].nThreadId == nThreadId)
                return i;
        }
    }
    return g_0000000141D38140;
}

inline void* Alloc_140EDE1C0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// The handle to a pooled slot.
struct Handle_140EDE1C0
{
    void* pSlot;                            // 0x00
    ~Handle_140EDE1C0();
};

struct Source_140EDE3D0
{
    Handle_140EDE1C0 sub_0000000140EDE3D0(Pool_140EDE4E0* pPool);   // 0x0000000140EDE3D0
};

// Per-thread pools, with a shared pool under a lock for threads without one.
struct Pools_140EDE1C0
{
    CRITICAL_SECTION tLock;                 // 0x00
    Pool_140EDE4E0 tShared;                 // 0x28
    Pool_140EDE4E0** ppThreadPools;         // 0x870
    unsigned int nThreadPools;              // 0x878

    Handle_140EDE1C0 Acquire();
};

struct Guard_140EDE1C0
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140EDE1C0(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140EDE1C0() { LeaveCriticalSection(pLock); }
};

// Takes a slot from this thread's pool, making the pool on first use; falls back to the shared pool under the lock.
// 0x0000000140EDE1C0
Handle_140EDE1C0 Pools_140EDE1C0::Acquire()
{
    Source_140EDE3D0* pSource = (Source_140EDE3D0*)this;
    unsigned int nSlot = ThreadSlot_140EDE1C0();
    if (nSlot < nThreadPools)
    {
        if (!ppThreadPools[nSlot])
        {
            void* pMemory = Alloc_140EDE1C0(0x848, 0x80);
            ppThreadPools[nSlot] = pMemory ? sub_0000000140EDE4E0((Pool_140EDE4E0*)pMemory) : nullptr;
        }
        if (ppThreadPools[nSlot])
            return pSource->sub_0000000140EDE3D0(ppThreadPools[nSlot]);
    }
    Guard_140EDE1C0 tGuard(&tLock);
    return pSource->sub_0000000140EDE3D0(&tShared);
}
