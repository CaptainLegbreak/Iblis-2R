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

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called (size, alignment, flags), since it stands in for the hook

// A slot number; the shared invalid one means there is none.
struct Index_140EEEAA0
{
    unsigned int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is an index object, not a plain int

struct ThreadSlot_140EDE1C0
{
    unsigned long nThreadId;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
extern bool g_0000000141D70762;   // 0x0000000141D70762
extern ThreadSlot_140EDE1C0* g_0000000141E2A280;   // 0x0000000141E2A280

inline void* Alloc_140EEEAA0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Lock_140EEEAA0
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140EEEAA0(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140EEEAA0() { LeaveCriticalSection(pSection); }
};

struct Pool_140EDF150
{
    char a[0x1158];

    Pool_140EDF150();   // 0x0000000140EDF150
};

struct Entry_140EDF040;
// A counted reference to a pool entry.
struct Ref_140EDF040
{
    Entry_140EDF040* pEntry;

    ~Ref_140EDF040();
};

struct Allocator_140EDF040
{
    Ref_140EDF040 sub_0000000140EDF040(Pool_140EDF150* pFirst);   // 0x0000000140EDF040
};

// Builds a pool, or returns null when there is no memory.
static __forceinline Pool_140EDF150* NewPool_140EEEAA0()
{
    void* pMemory = Alloc_140EEEAA0(sizeof(Pool_140EDF150), 0x80);
    if (pMemory)
        return new (pMemory) Pool_140EDF150;
    return nullptr;
}

template <class T>
struct Span_140EEEAA0
{
    T* pItems;
};

template <class T>
static __forceinline T& At_140EEEAA0(T* pItems, unsigned int nIndex)
{
    Span_140EEEAA0<T> tSpan;
    tSpan.pItems = pItems;
    const Span_140EEEAA0<T>& rSpan = tSpan;
    return rSpan.pItems[nIndex];
}

// Entry pools: one shared behind a lock, and one for each registered thread, built on first use.
struct Pools_140EEEAA0
{
    CRITICAL_SECTION tSection;              // 0x00
    Pool_140EDF150 tShared;                 // 0x28
    Pool_140EDF150** ppThreadPools;         // 0x1180
    unsigned int nThreadPools;              // 0x1188

};

// The calling thread's slot in the table of registered threads.
static __forceinline Index_140EEEAA0 GetThreadSlot_140EEEAA0()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141E2A280[i].nThreadId == nThreadId)
                return Index_140EEEAA0{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_140EEEAA0*)&g_0000000141D38140);
}

struct Owner_140EEEAA0
{
    char pad00[0x78];
    Pools_140EEEAA0* pPools;   // 0x78

    Ref_140EDF040 sub_0000000140EEEAA0();
};

// Takes an entry from the calling thread's pool, or from the shared one under its lock.
// 0x0000000140EEEAA0
Ref_140EDF040 Owner_140EEEAA0::sub_0000000140EEEAA0()
{
    Pools_140EEEAA0* pThis = pPools;
    const Index_140EEEAA0 tSlot = GetThreadSlot_140EEEAA0();
    if (tSlot.nValue < pThis->nThreadPools)
    {
        if (pThis->ppThreadPools[tSlot.nValue] || (pThis->ppThreadPools[tSlot.nValue] = NewPool_140EEEAA0()))
            return reinterpret_cast<Allocator_140EDF040*>(pThis)->sub_0000000140EDF040(At_140EEEAA0(pThis->ppThreadPools, tSlot.nValue));
    }
    Lock_140EEEAA0 tLock(&pThis->tSection);
    return reinterpret_cast<Allocator_140EDF040*>(pThis)->sub_0000000140EDF040(&pThis->tShared);
}
