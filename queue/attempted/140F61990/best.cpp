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

struct Pool_140F45F00;
Pool_140F45F00* sub_0000000140F45F00(Pool_140F45F00* pThis);   // 0x0000000140F45F00

typedef void* (*AllocHook_140F61990)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140F61990 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70

struct ThreadEntry_140F61990
{
    unsigned long nThreadId;                // 0x00
    char unk0x04[0x18 - 0x04];
};
extern ThreadEntry_140F61990* g_0000000141E2A280;   // 0x0000000141E2A280
extern bool g_0000000141D70762;   // 0x0000000141D70762
extern int g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int ThreadSlot_140F61990()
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

inline void* Alloc_140F61990(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Handle_140F61990
{
    void* pSlot;                            // 0x00
    ~Handle_140F61990();
};

struct Source_140F61CF0
{
    Handle_140F61990 sub_0000000140F61CF0(Pool_140F45F00* pPool);   // 0x0000000140F61CF0
};

struct Pools_140F61990
{
    CRITICAL_SECTION tLock;                 // 0x00
    char tShared[0xa160 - 0x28];            // 0x28
    Pool_140F45F00** ppThreadPools;         // 0xa160
    unsigned int nThreadPools;              // 0xa168

    Handle_140F61990 Acquire();
};

struct Guard_140F61990
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140F61990(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140F61990() { LeaveCriticalSection(pLock); }
};

// 0x0000000140F61990
Handle_140F61990 Pools_140F61990::Acquire()
{
    Source_140F61CF0* pSource = (Source_140F61CF0*)this;
    unsigned int nSlot = ThreadSlot_140F61990();
    if (nSlot < nThreadPools)
    {
        if (!ppThreadPools[nSlot])
        {
            void* pMemory = Alloc_140F61990(0xa138, 0x80);
            ppThreadPools[nSlot] = pMemory ? sub_0000000140F45F00((Pool_140F45F00*)pMemory) : nullptr;
        }
        if (ppThreadPools[nSlot])
            return pSource->sub_0000000140F61CF0(ppThreadPools[nSlot]);
    }
    Guard_140F61990 tGuard(&tLock);
    return pSource->sub_0000000140F61CF0((Pool_140F45F00*)tShared);
}
