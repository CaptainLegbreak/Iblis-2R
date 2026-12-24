// iblis: std:c++17
#include <atomic>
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
extern int g_0000000141C48D48;   // 0x0000000141C48D48

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140F240B0
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

// Counted reference: copies take a reference, the last one destroys and frees the object.
struct Ref_0000000140F17E50
{
    Shared_0000000140F240B0* pObject;

    __forceinline Ref_0000000140F17E50(const Ref_0000000140F17E50& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    __forceinline ~Ref_0000000140F17E50()
    {
        Shared_0000000140F240B0* p = pObject;
        if (p && p->nRefs-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Registry_0000000140F17E50;

struct Factory_0000000140F240B0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual Shared_0000000140F240B0* Create(Registry_0000000140F17E50* pRegistry, unsigned int nTypeId, const Ref_0000000140F17E50& tSource,
                                            bool bFlag, void* pArg, int* pnAlign, void* pExtra);   // +0x20
};

struct Guard_0000000140F240B0
{
    CRITICAL_SECTION* pLock;
    __forceinline explicit Guard_0000000140F240B0(CRITICAL_SECTION* pIn) : pLock(pIn) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_0000000140F240B0() { LeaveCriticalSection(pLock); }
};

struct Handle_0000000140F240B0
{
    Shared_0000000140F240B0* pObject;              // 0x00
    Registry_0000000140F17E50* pRegistry;          // 0x08

    __forceinline Handle_0000000140F240B0(Registry_0000000140F17E50* pIn, Shared_0000000140F240B0* p) : pObject(p)
    {
        if (pObject)
            ++pObject->nRefs;
        pRegistry = p ? pIn : 0;
    }
};

struct Registry_0000000140F17E50
{
    void* pVtbl;                                   // 0x00
    CRITICAL_SECTION tLock;                        // 0x08
    Factory_0000000140F240B0** ppFactories;        // 0x30
    unsigned int nFactories;                       // 0x38

    __forceinline Factory_0000000140F240B0* Find(unsigned int nTypeId)
    {
        Guard_0000000140F240B0 tGuard(&tLock);
        if (nTypeId < nFactories)
            return ppFactories[nTypeId];
        return 0;
    }
    Handle_0000000140F240B0 sub_0000000140F240B0(const Ref_0000000140F17E50& tSource, bool bFlag, void* pArg);
};
void sub_0000000140EB7530(Registry_0000000140F17E50* pRegistry, Ref_0000000140F17E50* pSource, bool* pbFlag, int* pnAlign);   // 0x0000000140EB7530

__forceinline unsigned int GetTypeId_0000000140F240B0()
{
    int nTypeId = g_0000000141C48D48;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141DCBDF0);
        if (g_0000000141C48D48 < 0)
            g_0000000141C48D48 = ++g_0000000141CFAE94;
        LeaveCriticalSection(&g_0000000141DCBDF0);
        nTypeId = g_0000000141C48D48;
    }
    return nTypeId;
}

// Makes an object of the lazily numbered type through its registered factory and returns it with its registry.
// 0x0000000140F240B0
Handle_0000000140F240B0 Registry_0000000140F17E50::sub_0000000140F240B0(const Ref_0000000140F17E50& tSource, bool bFlag, void* pArg)
{
    int nAlign = 0x10000;
    unsigned int nTypeId = GetTypeId_0000000140F240B0();
    Factory_0000000140F240B0* pFactory = Find(nTypeId);
    Shared_0000000140F240B0* pObject = 0;
    if (pFactory)
    {
        Ref_0000000140F17E50 tCopy(tSource);
        bFlag = false;
        sub_0000000140EB7530(this, &tCopy, &bFlag, &nAlign);
        pObject = pFactory->Create(this, nTypeId, tCopy, bFlag, pArg, &nAlign, 0);
    }
    return Handle_0000000140F240B0(this, pObject);
}
