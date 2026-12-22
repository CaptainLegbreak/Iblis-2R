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
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D37F34;   // 0x0000000141D37F34

typedef void (*Free_00000001410409E0)(void* pMemory, int nFlags);
extern Free_00000001410409E0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_00000001410409E0
{
    virtual void Destroy(int nFlags);
};

struct Shared_00000001410409E0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Guard_00000001410409E0
{
    CRITICAL_SECTION* pLock;
    __forceinline explicit Guard_00000001410409E0(CRITICAL_SECTION* pIn) : pLock(pIn) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_00000001410409E0() { LeaveCriticalSection(pLock); }
};

struct Registry_00000001410409E0
{
    void* pVtbl;                                   // 0x00
    CRITICAL_SECTION tLock;                        // 0x08
    Object_00000001410409E0** ppEntries;           // 0x30
    unsigned int nEntries;                         // 0x38

    __forceinline void Remove(int nTypeId, Object_00000001410409E0* pObject)
    {
        if (pObject)
        {
            Guard_00000001410409E0 tGuard(&tLock);
            if ((unsigned)nTypeId < nEntries && ppEntries[nTypeId] == pObject)
                ppEntries[nTypeId] = 0;
        }
    }
};

struct SharedPtr_00000001410409E0
{
    Shared_00000001410409E0* p;
    __forceinline explicit SharedPtr_00000001410409E0(Shared_00000001410409E0* pIn) : p(pIn) { _InterlockedIncrement(&p->nRefs); }
    SharedPtr_00000001410409E0(const SharedPtr_00000001410409E0& tOther);
    ~SharedPtr_00000001410409E0();
};

extern Object_00000001410409E0* g_0000000141E0F1F8;   // 0x0000000141E0F1F8
extern Registry_00000001410409E0* g_0000000141DEA0C0;   // 0x0000000141DEA0C0
extern Shared_00000001410409E0* g_0000000141EBBCE8;   // 0x0000000141EBBCE8
void sub_00000001407EAE40(SharedPtr_00000001410409E0 tShared);   // 0x00000001407EAE40

static __forceinline int TypeId_00000001410409E0()
{
    if (g_0000000141D37F34 < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D37F34 < 0)
            g_0000000141D37F34 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
    }
    return g_0000000141D37F34;
}

static __forceinline void Free_00000001410409E0_(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// Shutdown: unregisters the singleton at g_0000000141E0F1F8 from the registry slot of its lazily numbered type id,
// destroys and frees it and clears the pointer; then hands a new reference to the shared object at
// g_0000000141EBBCE8 to sub_00000001407EAE40 and drops the global's own reference (destroying and freeing it on
// the last one).
// 0x00000001410409E0
void sub_00000001410409E0()
{
    if (g_0000000141E0F1F8)
    {
        Object_00000001410409E0* pObject = g_0000000141E0F1F8;
        Registry_00000001410409E0* pRegistry = g_0000000141DEA0C0;
        pRegistry->Remove(TypeId_00000001410409E0(), pObject);
        Object_00000001410409E0* pDead = g_0000000141E0F1F8;
        if (pDead)
        {
            pDead->Destroy(0);
            Free_00000001410409E0_(pDead);
        }
        g_0000000141E0F1F8 = 0;
    }
    if (g_0000000141EBBCE8)
    {
        sub_00000001407EAE40(SharedPtr_00000001410409E0(g_0000000141EBBCE8));
        Shared_00000001410409E0* pShared = g_0000000141EBBCE8;
        if (pShared)
        {
            g_0000000141EBBCE8 = 0;
            if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            {
                pShared->Destroy(0);
                Free_00000001410409E0_(pShared);
            }
        }
    }
}
