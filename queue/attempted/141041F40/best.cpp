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
extern int g_0000000141D37F38;   // 0x0000000141D37F38

typedef void (*Free_0000000141041F40)(void* pMemory, int nFlags);
extern Free_0000000141041F40 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_0000000141041F40
{
    virtual void Destroy(int nFlags);
};

struct Shared_0000000141041F40
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Guard_0000000141041F40
{
    CRITICAL_SECTION* pLock;
    __forceinline explicit Guard_0000000141041F40(CRITICAL_SECTION* pIn) : pLock(pIn) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_0000000141041F40() { LeaveCriticalSection(pLock); }
};

struct Registry_0000000141041F40
{
    void* pVtbl;                                   // 0x00
    CRITICAL_SECTION tLock;                        // 0x08
    Object_0000000141041F40** ppEntries;           // 0x30
    unsigned int nEntries;                         // 0x38

    __forceinline void Remove(int nTypeId, Object_0000000141041F40* pObject)
    {
        if (pObject)
        {
            Guard_0000000141041F40 tGuard(&tLock);
            if ((unsigned)nTypeId < nEntries && ppEntries[nTypeId] == pObject)
                ppEntries[nTypeId] = 0;
        }
    }
};

struct SharedPtr_0000000141041F40
{
    Shared_0000000141041F40* p;
    __forceinline explicit SharedPtr_0000000141041F40(Shared_0000000141041F40* pIn) : p(pIn) { _InterlockedIncrement(&p->nRefs); }
    SharedPtr_0000000141041F40(const SharedPtr_0000000141041F40& tOther);
    ~SharedPtr_0000000141041F40();
};

extern Object_0000000141041F40* g_0000000141E0F1C0;   // 0x0000000141E0F1C0
extern Registry_0000000141041F40* g_0000000141DEA0C0;   // 0x0000000141DEA0C0
extern Shared_0000000141041F40* g_0000000141EBBCE0;   // 0x0000000141EBBCE0
void sub_00000001407EAE40(SharedPtr_0000000141041F40 tShared);   // 0x00000001407EAE40

static __forceinline int TypeId_0000000141041F40()
{
    if (g_0000000141D37F38 < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D37F38 < 0)
            g_0000000141D37F38 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
    }
    return g_0000000141D37F38;
}

static __forceinline void Free_0000000141041F40_(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

// Shutdown: unregisters the singleton at g_0000000141E0F1C0 from the registry slot of its lazily numbered type id,
// destroys and frees it and clears the pointer; then hands a new reference to the shared object at
// g_0000000141EBBCE0 to sub_00000001407EAE40 and drops the global's own reference (destroying and freeing it on
// the last one).
// 0x0000000141041F40
void sub_0000000141041F40()
{
    if (g_0000000141E0F1C0)
    {
        Object_0000000141041F40* pObject = g_0000000141E0F1C0;
        Registry_0000000141041F40* pRegistry = g_0000000141DEA0C0;
        pRegistry->Remove(TypeId_0000000141041F40(), pObject);
        Object_0000000141041F40* pDead = g_0000000141E0F1C0;
        if (pDead)
        {
            pDead->Destroy(0);
            Free_0000000141041F40_(pDead);
        }
        g_0000000141E0F1C0 = 0;
    }
    if (g_0000000141EBBCE0)
    {
        sub_00000001407EAE40(SharedPtr_0000000141041F40(g_0000000141EBBCE0));
        Shared_0000000141041F40* pShared = g_0000000141EBBCE0;
        if (pShared)
        {
            g_0000000141EBBCE0 = 0;
            if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            {
                pShared->Destroy(0);
                Free_0000000141041F40_(pShared);
            }
        }
    }
}
