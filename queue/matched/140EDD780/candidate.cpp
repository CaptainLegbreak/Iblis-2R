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
struct Index_140EDD780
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

inline void* Alloc_140EDD780(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Lock_140EDD780
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140EDD780(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140EDD780() { LeaveCriticalSection(pSection); }
};

struct Pool_140EC1F70
{
    char a[0x7938];

    Pool_140EC1F70();   // 0x0000000140EC1F70
};

struct Entry_140EDDAE0;
// A counted reference to a pool entry.
struct Ref_140EDDAE0
{
    Entry_140EDDAE0* pEntry;

    ~Ref_140EDDAE0();
};

struct Allocator_140EDDAE0
{
    Ref_140EDDAE0 sub_0000000140EDDAE0(Pool_140EC1F70* pFirst);   // 0x0000000140EDDAE0
};

// Builds a pool, or returns null when there is no memory.
static __forceinline Pool_140EC1F70* NewPool_140EDD780()
{
    void* pMemory = Alloc_140EDD780(sizeof(Pool_140EC1F70), 0x80);
    if (pMemory)
        return new (pMemory) Pool_140EC1F70;
    return nullptr;
}

template <class T>
struct Span_140EDD780
{
    T* pItems;
};

template <class T>
static __forceinline T& At_140EDD780(T* pItems, unsigned int nIndex)
{
    Span_140EDD780<T> tSpan;
    tSpan.pItems = pItems;
    const Span_140EDD780<T>& rSpan = tSpan;
    return rSpan.pItems[nIndex];
}

// Entry pools: one shared behind a lock, and one for each registered thread, built on first use.
struct Pools_140EDD780
{
    CRITICAL_SECTION tSection;              // 0x00
    Pool_140EC1F70 tShared;                 // 0x28
    Pool_140EC1F70** ppThreadPools;         // 0x7960
    unsigned int nThreadPools;              // 0x7968

    Ref_140EDDAE0 sub_0000000140EDD780();
};

// The calling thread's slot in the table of registered threads.
static __forceinline Index_140EDD780 GetThreadSlot_140EDD780()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141CF8314 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141D3AFD0[i].nThreadId == nThreadId)
                return Index_140EDD780{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_140EDD780*)&g_0000000141C48F60);
}

// Takes an entry from the calling thread's pool, or from the shared one under its lock.
// 0x0000000140EDD780
Ref_140EDDAE0 Pools_140EDD780::sub_0000000140EDD780()
{
    const Index_140EDD780 tSlot = GetThreadSlot_140EDD780();
    if (tSlot.nValue < nThreadPools)
    {
        if (ppThreadPools[tSlot.nValue] || (ppThreadPools[tSlot.nValue] = NewPool_140EDD780()))
            return reinterpret_cast<Allocator_140EDDAE0*>(this)->sub_0000000140EDDAE0(At_140EDD780(ppThreadPools, tSlot.nValue));
    }
    Lock_140EDD780 tLock(&tSection);
    return reinterpret_cast<Allocator_140EDDAE0*>(this)->sub_0000000140EDDAE0(&tShared);
}
