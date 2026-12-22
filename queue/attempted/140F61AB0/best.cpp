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

struct Pool_140F462A0;
Pool_140F462A0* sub_0000000140F462A0(Pool_140F462A0* pThis);   // 0x0000000140F462A0

typedef void* (*AllocHook_140F61AB0)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F61AB0 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct ThreadEntry_140F61AB0
{
    unsigned long nThreadId;                // 0x00
    char unk0x04[0x18 - 0x04];
};
extern ThreadEntry_140F61AB0* g_0000000141E2A280;   // 0x0000000141E2A280
extern bool g_0000000141D70762;   // 0x0000000141D70762
extern int g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int ThreadSlot_140F61AB0()
{
    unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        ThreadEntry_140F61AB0* pEntries = g_0000000141E2A280;
        unsigned int i = 0;
        do
        {
            if (pEntries[i].nThreadId == nThreadId)
                return i;
        } while (++i < 0x80);
    }
    return g_0000000141D38140;
}

inline void* Alloc_140F61AB0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Handle_140F61AB0
{
    void* pSlot;                            // 0x00
    ~Handle_140F61AB0();
};

struct Source_140F61E10
{
    Handle_140F61AB0 sub_0000000140F61E10(Pool_140F462A0* pPool);   // 0x0000000140F61E10
};

struct Pools_140F61AB0
{
    CRITICAL_SECTION tLock;                 // 0x00
    char tShared[0x7960 - 0x28];            // 0x28
    Pool_140F462A0** ppThreadPools;         // 0x7960
    unsigned int nThreadPools;              // 0x7968

    Handle_140F61AB0 Acquire();
};

struct Guard_140F61AB0
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140F61AB0(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140F61AB0() { LeaveCriticalSection(pLock); }
};

// 0x0000000140F61AB0
Handle_140F61AB0 Pools_140F61AB0::Acquire()
{
    Source_140F61E10* pSource = (Source_140F61E10*)0;
    unsigned int nSlot = ThreadSlot_140F61AB0();
    if (nSlot < nThreadPools)
    {
        if (!ppThreadPools[nSlot])
        {
            void* pMemory = Alloc_140F61AB0(0x7938, 0x80);
            Pool_140F462A0* pPool = pMemory ? sub_0000000140F462A0((Pool_140F462A0*)pMemory) : nullptr;
            ppThreadPools[nSlot] = pPool;
            if (!pPool)
                goto Shared;
        }
        return pSource->sub_0000000140F61E10(ppThreadPools[nSlot]);
    }
Shared:
    Guard_140F61AB0 tGuard(&tLock);
    return pSource->sub_0000000140F61E10((Pool_140F462A0*)tShared);
}
