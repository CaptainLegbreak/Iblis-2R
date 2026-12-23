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
extern CRITICAL_SECTION g_0000000141EBB1C0;   // 0x0000000141EBB1C0
extern int g_0000000141DEA0C8;   // 0x0000000141DEA0C8
extern int g_0000000141D33080;   // 0x0000000141D33080

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140EF3770
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

// Counted reference: copies take a reference, the last one destroys and frees the object.
struct Ref_0000000140EF3770
{
    Shared_0000000140EF3770* pObject;

    __forceinline Ref_0000000140EF3770(const Ref_0000000140EF3770& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    __forceinline ~Ref_0000000140EF3770()
    {
        Shared_0000000140EF3770* p = pObject;
        if (p && p->nRefs-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

struct Registry_0000000140EF3770;

struct Factory_0000000140EF3770
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual Shared_0000000140EF3770* Create(Registry_0000000140EF3770* pRegistry, unsigned int nTypeId, const Ref_0000000140EF3770& tSource,
                                            bool bFlag, void* pArg, int* pnAlign, void* pExtra);   // +0x20
};

struct Guard_0000000140EF3770
{
    CRITICAL_SECTION* pLock;
    __forceinline explicit Guard_0000000140EF3770(CRITICAL_SECTION* pIn) : pLock(pIn) { EnterCriticalSection(pLock); }
    __forceinline ~Guard_0000000140EF3770() { LeaveCriticalSection(pLock); }
};

struct Handle_0000000140EF3770
{
    Shared_0000000140EF3770* pObject;              // 0x00
    Registry_0000000140EF3770* pRegistry;          // 0x08

    __forceinline Handle_0000000140EF3770(Registry_0000000140EF3770* pIn, Shared_0000000140EF3770* p) : pObject(p)
    {
        if (pObject)
            ++pObject->nRefs;
        pRegistry = p ? pIn : 0;
    }
};

struct Registry_0000000140EF3770
{
    void* pVtbl;                                   // 0x00
    CRITICAL_SECTION tLock;                        // 0x08
    Factory_0000000140EF3770** ppFactories;        // 0x30
    unsigned int nFactories;                       // 0x38

    __forceinline Factory_0000000140EF3770* Find(unsigned int nTypeId)
    {
        Guard_0000000140EF3770 tGuard(&tLock);
        if (nTypeId < nFactories)
            return ppFactories[nTypeId];
        return 0;
    }
    Handle_0000000140EF3770 sub_0000000140EF3770(const Ref_0000000140EF3770& tSource, bool bFlag, void* pArg);
};
struct Ref_0000000140F9C180;
struct Registry_0000000140F9C180;
void sub_0000000140F3B860(Registry_0000000140F9C180* pRegistry, Ref_0000000140F9C180* pSource, bool* pbFlag, int* pnAlign);   // 0x0000000140F3B860

__forceinline unsigned int GetTypeId_0000000140EF3770()
{
    int nTypeId = g_0000000141D33080;
    if (nTypeId < 0)
    {
        EnterCriticalSection(&g_0000000141EBB1C0);
        if (g_0000000141D33080 < 0)
            g_0000000141D33080 = ++g_0000000141DEA0C8;
        LeaveCriticalSection(&g_0000000141EBB1C0);
        nTypeId = g_0000000141D33080;
    }
    return nTypeId;
}

// Makes an object of the lazily numbered type through its registered factory and returns it with its registry.
// 0x0000000140EF3770
Handle_0000000140EF3770 Registry_0000000140EF3770::sub_0000000140EF3770(const Ref_0000000140EF3770& tSource, bool bFlag, void* pArg)
{
    int nAlign = 0x10000;
    unsigned int nTypeId = GetTypeId_0000000140EF3770();
    Factory_0000000140EF3770* pFactory = Find(nTypeId);
    Shared_0000000140EF3770* pObject = 0;
    if (pFactory)
    {
        Ref_0000000140EF3770 tCopy(tSource);
        bFlag = false;
        sub_0000000140F3B860((Registry_0000000140F9C180*)this, (Ref_0000000140F9C180*)&tCopy, &bFlag, &nAlign);
        pObject = pFactory->Create(this, nTypeId, tCopy, bFlag, pArg, &nAlign, 0);
    }
    return Handle_0000000140EF3770(this, pObject);
}
