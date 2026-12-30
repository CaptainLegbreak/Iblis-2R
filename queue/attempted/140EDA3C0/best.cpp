#include <atomic>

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

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

// A slot number; the shared invalid one means there is none.
struct Index_140EDD660
{
    unsigned int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct ThreadSlot_140E59EF0
{
    unsigned long nThreadId;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern bool g_0000000141CF8314;   // 0x0000000141CF8314
extern ThreadSlot_140E59EF0* g_0000000141D3AFD0;   // 0x0000000141D3AFD0

inline void* Alloc_140EDD660(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Lock_140EDD660
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140EDD660(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140EDD660() { LeaveCriticalSection(pSection); }
};

struct Pool_140EC2140
{
    char a[0x38b8];
};
Pool_140EC2140* sub_0000000140EC2140(Pool_140EC2140* pThis);   // 0x0000000140EC2140

struct Pair { void* a; void* b; Pair() {} Pair(void* x, void* y) : a(x), b(y) {} };
struct Entry_140EDDBF0
{
    virtual void Slot0(int nFlags);
    virtual void Recycle();
    __forceinline bool Drop() { return nRefs-- == 1; }
    std::atomic<int> nRefs;                  // 0x08
    char a0c[0x60 - 0x0c];
    union { struct { void* pTarget;                          // 0x60
    void* pContext; };  Pair tDelegate; };                       // 0x68
    __forceinline void Set(void* const& a, void* const& b) { pTarget = a; pContext = b; }
};
// A counted reference to an entry.
struct Ref_140EDDBF0
{
    Entry_140EDDBF0* pEntry;

    Ref_140EDDBF0(const Ref_140EDDBF0&);
};
struct Allocator_140EDDBF0
{
    Ref_140EDDBF0 sub_0000000140EDDBF0(Pool_140EC2140* pFirst);   // 0x0000000140EDDBF0
};

// Builds a pool, or returns null when there is no memory.
static __forceinline Pool_140EC2140* NewPool_140EDD660()
{
    void* pMemory = Alloc_140EDD660(sizeof(Pool_140EC2140), 0x80);
    if (pMemory)
        return sub_0000000140EC2140(static_cast<Pool_140EC2140*>(pMemory));
    return nullptr;
}

template <class T>
struct Span_140EDD660
{
    T* pItems;
};

template <class T>
static __forceinline T& At_140EDD660(T* pItems, unsigned int nIndex)
{
    Span_140EDD660<T> tSpan;
    tSpan.pItems = pItems;
    const Span_140EDD660<T>& rSpan = tSpan;
    return rSpan.pItems[nIndex];
}

// The calling thread's slot in the table of registered threads.
static __forceinline Index_140EDD660 GetThreadSlot_140EDD660()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141CF8314 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141D3AFD0[i].nThreadId == nThreadId)
                return Index_140EDD660{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_140EDD660*)&g_0000000141C48F60);
}

// Entry pools: one shared behind a lock, and one for each registered thread, built on first use.
struct Pools_140EDA3C0
{
    CRITICAL_SECTION tSection;              // 0x00
    Pool_140EC2140 tShared;                 // 0x28
    Pool_140EC2140** ppThreadPools;         // 0x38e0
    unsigned int nThreadPools;              // 0x38e8

    // Takes an entry from the calling thread's pool, or from the shared one under its lock.
    __forceinline Ref_140EDDBF0 Take()
    {
        const Index_140EDD660 tSlot = GetThreadSlot_140EDD660();
        if (tSlot.nValue < nThreadPools)
        {
            if (ppThreadPools[tSlot.nValue] || (ppThreadPools[tSlot.nValue] = NewPool_140EDD660()))
                return reinterpret_cast<Allocator_140EDDBF0*>(this)->sub_0000000140EDDBF0(At_140EDD660(ppThreadPools, tSlot.nValue));
        }
        Lock_140EDD660 tLock(&tSection);
        return reinterpret_cast<Allocator_140EDDBF0*>(this)->sub_0000000140EDDBF0(&tShared);
    }
};
struct Engine_141D1F6F0
{
    char a00[0x3b230];
    Pools_140EDA3C0 tPools;                 // 0x3b230
};
extern Engine_141D1F6F0* g_0000000141D1F6F0;   // 0x0000000141D1F6F0

struct Target_140E7B850;
struct Ref_140E7B850;
void sub_0000000140E7B850(Target_140E7B850* pTarget, const Ref_140E7B850* pRef);   // 0x0000000140E7B850
struct Counter_140E85D80;
template <class T> __forceinline void Assign(T& tTo, const T& tFrom) { tTo = tFrom; }
template <class T> __forceinline T& Get(T& tFrom) { return tFrom; }
void sub_0000000140E85D80(Counter_140E85D80* pCounter, Entry_140EDDBF0* pEntry);   // 0x0000000140E85D80

// Makes an entry for a target and its context, has the counter follow it and puts it in the list.
// 0x0000000140EDA3C0
void sub_0000000140EDA3C0(void* pTarget, void* pUnused, void* pContext, Target_140E7B850* pList, Counter_140E85D80* pCounter)
{
    Ref_140EDDBF0 tEntry = g_0000000141D1F6F0->tPools.Take();
    if (Entry_140EDDBF0* const pEntry = tEntry.pEntry)
    {
        pEntry->pTarget = pTarget;
        pEntry->pContext = pContext;
        sub_0000000140E85D80(pCounter, pEntry);
        sub_0000000140E7B850(pList, reinterpret_cast<const Ref_140E7B850*>(&tEntry));
        if (_InterlockedExchangeAdd((volatile long*)&pEntry->nRefs, -1) == 1)
            tEntry.pEntry->Recycle();
    }
}
