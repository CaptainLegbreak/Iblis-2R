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
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Pool_140EDF150;
Pool_140EDF150* sub_0000000140EDF150(Pool_140EDF150* pThis);   // 0x0000000140EDF150

typedef void* (*AllocHook_140EEEAA0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140EEEAA0 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct ThreadEntry_140EEEAA0
{
    unsigned long nThreadId;                // 0x00
    char unk0x04[0x18 - 0x04];
};
extern ThreadEntry_140EEEAA0* g_0000000141E2A280;   // 0x0000000141E2A280
extern bool g_0000000141D70762;   // 0x0000000141D70762
extern int g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int ThreadSlot_140EEEAA0()
{
    unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        ThreadEntry_140EEEAA0* pEntries = g_0000000141E2A280;
        unsigned int i = 0;
        do
        {
            if (pEntries[i].nThreadId == nThreadId)
                return i;
        } while (++i < 0x80);
    }
    return g_0000000141D38140;
}

inline void* Alloc_140EEEAA0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Handle_140EEEAA0
{
    void* pSlot;                            // 0x00
    ~Handle_140EEEAA0();
};

struct Source_140EDF040
{
    Handle_140EEEAA0 sub_0000000140EDF040(Pool_140EDF150* pPool);   // 0x0000000140EDF040
};

struct Pools_140EEEAA0
{
    CRITICAL_SECTION tLock;                 // 0x00
    char tShared[0x1180 - 0x28];            // 0x28
    Pool_140EDF150** ppThreadPools;         // 0x1180
    unsigned int nThreadPools;              // 0x1188

    __forceinline Handle_140EEEAA0 Acquire();
};

struct Guard_140EEEAA0
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140EEEAA0(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140EEEAA0() { LeaveCriticalSection(pLock); }
};

inline Handle_140EEEAA0 Pools_140EEEAA0::Acquire()
{
    Source_140EDF040* pSource = (Source_140EDF040*)0;
    unsigned int nSlot = ThreadSlot_140EEEAA0();
    if (nSlot < nThreadPools)
    {
        if (!ppThreadPools[nSlot])
        {
            void* pMemory = Alloc_140EEEAA0(0x1158, 0x80);
            Pool_140EDF150* pPool = pMemory ? sub_0000000140EDF150((Pool_140EDF150*)pMemory) : nullptr;
            ppThreadPools[nSlot] = pPool;
            if (!pPool)
                goto Shared;
        }
        return pSource->sub_0000000140EDF040(ppThreadPools[nSlot]);
    }
Shared:
    Guard_140EEEAA0 tGuard(&tLock);
    return pSource->sub_0000000140EDF040((Pool_140EDF150*)tShared);
}

struct Owner_140EEEAA0
{
    char pad00[0x78];
    Pools_140EEEAA0* pPools;                // 0x78

    Handle_140EEEAA0 Acquire();
};

// 0x0000000140EEEAA0
Handle_140EEEAA0 Owner_140EEEAA0::Acquire()
{
    return pPools->Acquire();
}
