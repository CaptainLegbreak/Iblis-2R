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

inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

// A slot number; the shared invalid one means there is none.
struct Index_140E6A770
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

inline void* Alloc_140E6A770(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Lock_140E6A770
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140E6A770(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140E6A770() { LeaveCriticalSection(pSection); }
};

struct Pool_140E5AE80
{
    char a[0x1158];

    Pool_140E5AE80();   // 0x0000000140E5AE80
};

struct Entry_140E5AD70;
// A counted reference to a pool entry.
struct Ref_140E5AD70
{
    Entry_140E5AD70* pEntry;

    ~Ref_140E5AD70();
};

struct Allocator_140E5AD70
{
    Ref_140E5AD70 sub_0000000140E5AD70(Pool_140E5AE80* pFirst);   // 0x0000000140E5AD70
};

// Builds a pool, or returns null when there is no memory.
static __forceinline Pool_140E5AE80* NewPool_140E6A770()
{
    void* pMemory = Alloc_140E6A770(sizeof(Pool_140E5AE80), 0x80);
    if (pMemory)
        return new (pMemory) Pool_140E5AE80;
    return nullptr;
}

template <class T>
struct Span_140E6A770
{
    T* pItems;
};

template <class T>
static __forceinline T& At_140E6A770(T* pItems, unsigned int nIndex)
{
    Span_140E6A770<T> tSpan;
    tSpan.pItems = pItems;
    const Span_140E6A770<T>& rSpan = tSpan;
    return rSpan.pItems[nIndex];
}

// Entry pools: one shared behind a lock, and one for each registered thread, built on first use.
struct Pools_140E6A770
{
    CRITICAL_SECTION tSection;              // 0x00
    Pool_140E5AE80 tShared;                 // 0x28
    Pool_140E5AE80** ppThreadPools;         // 0x1180
    unsigned int nThreadPools;              // 0x1188

};

// The calling thread's slot in the table of registered threads.
static __forceinline Index_140E6A770 GetThreadSlot_140E6A770()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141CF8314 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141D3AFD0[i].nThreadId == nThreadId)
                return Index_140E6A770{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_140E6A770*)&g_0000000141C48F60);
}

struct Owner_140E6A770
{
    char pad00[0x78];
    Pools_140E6A770* pPools;   // 0x78

    Ref_140E5AD70 sub_0000000140E6A770();
};

// Takes an entry from the calling thread's pool, or from the shared one under its lock.
// 0x0000000140E6A770
Ref_140E5AD70 Owner_140E6A770::sub_0000000140E6A770()
{
    Pools_140E6A770* pThis = pPools;
    const Index_140E6A770 tSlot = GetThreadSlot_140E6A770();
    if (tSlot.nValue < pThis->nThreadPools)
    {
        if (pThis->ppThreadPools[tSlot.nValue] || (pThis->ppThreadPools[tSlot.nValue] = NewPool_140E6A770()))
            return reinterpret_cast<Allocator_140E5AD70*>(pThis)->sub_0000000140E5AD70(At_140E6A770(pThis->ppThreadPools, tSlot.nValue));
    }
    Lock_140E6A770 tLock(&pThis->tSection);
    return reinterpret_cast<Allocator_140E5AD70*>(pThis)->sub_0000000140E5AD70(&pThis->tShared);
}
