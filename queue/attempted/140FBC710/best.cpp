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
extern CRITICAL_SECTION g_0000000141DCBDF0;   // 0x0000000141DCBDF0
extern int g_0000000141CFAE94;   // 0x0000000141CFAE94
extern int g_0000000141C48D44;   // 0x0000000141C48D44

typedef void (*Free_0000000140FBC710)(void* pMemory, int nFlags);
extern Free_0000000140FBC710 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Object_0000000140FBC710
{
    virtual void Destroy(int nFlags);
};

struct Shared_0000000140FBC710
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Guard_0000000140FBC710
{
    CRITICAL_SECTION* pLock;
    __forceinline explicit Guard_0000000140FBC710(CRITICAL_SECTION* pIn) : pLock(pIn) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_0000000140FBC710() { LeaveCriticalSection(pLock); }
};

struct Registry_0000000140FBC710
{
    void* pVtbl;                                   // 0x00
    CRITICAL_SECTION tLock;                        // 0x08
    Object_0000000140FBC710** ppEntries;           // 0x30
    unsigned int nEntries;                         // 0x38

    __forceinline void Remove(int nTypeId, Object_0000000140FBC710* pObject)
    {
        if (pObject)
        {
            Guard_0000000140FBC710 tGuard(&tLock);
            if ((unsigned)nTypeId < nEntries && ppEntries[nTypeId] == pObject)
                ppEntries[nTypeId] = 0;
        }
    }
};

struct SharedPtr_0000000140FBC710
{
    Shared_0000000140FBC710* p;
    __forceinline explicit SharedPtr_0000000140FBC710(Shared_0000000140FBC710* pIn) : p(pIn) { _InterlockedIncrement(&p->nRefs); }
    SharedPtr_0000000140FBC710(const SharedPtr_0000000140FBC710& tOther);
    ~SharedPtr_0000000140FBC710();
};

extern Object_0000000140FBC710* g_0000000141D1FFC8;   // 0x0000000141D1FFC8
extern Registry_0000000140FBC710* g_0000000141CFAEB8;   // 0x0000000141CFAEB8
extern Shared_0000000140FBC710* g_0000000141DCC918;   // 0x0000000141DCC918
void sub_0000000140779D20(SharedPtr_0000000140FBC710 tShared);   // 0x0000000140779D20

static __forceinline int TypeId_0000000140FBC710()
{
    if (g_0000000141C48D44 < 0)
    {
        EnterCriticalSection(&g_0000000141DCBDF0);
        if (g_0000000141C48D44 < 0)
            g_0000000141C48D44 = ++g_0000000141CFAE94;
        LeaveCriticalSection(&g_0000000141DCBDF0);
    }
    return g_0000000141C48D44;
}

static __forceinline void Free_0000000140FBC710_(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

// Shutdown: unregisters the singleton at g_0000000141D1FFC8 from the registry slot of its lazily numbered type id,
// destroys and frees it and clears the pointer; then hands a new reference to the shared object at
// g_0000000141DCC918 to sub_0000000140779D20 and drops the global's own reference (destroying and freeing it on
// the last one).
// 0x0000000140FBC710
void sub_0000000140FBC710()
{
    if (g_0000000141D1FFC8)
    {
        Object_0000000140FBC710* pObject = g_0000000141D1FFC8;
        Registry_0000000140FBC710* pRegistry = g_0000000141CFAEB8;
        pRegistry->Remove(TypeId_0000000140FBC710(), pObject);
        Object_0000000140FBC710* pDead = g_0000000141D1FFC8;
        if (pDead)
        {
            pDead->Destroy(0);
            Free_0000000140FBC710_(pDead);
        }
        g_0000000141D1FFC8 = 0;
    }
    if (g_0000000141DCC918)
    {
        sub_0000000140779D20(SharedPtr_0000000140FBC710(g_0000000141DCC918));
        Shared_0000000140FBC710* pShared = g_0000000141DCC918;
        if (pShared)
        {
            g_0000000141DCC918 = 0;
            if (_InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
            {
                pShared->Destroy(0);
                Free_0000000140FBC710_(pShared);
            }
        }
    }
}
