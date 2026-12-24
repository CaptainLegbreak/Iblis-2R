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
struct Index_140FFE070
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

inline void* Alloc_140FFE070(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct Lock_140FFE070
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_140FFE070(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_140FFE070() { LeaveCriticalSection(pSection); }
};

struct Pool_140EC26B0
{
    char a[0x1a138];

    Pool_140EC26B0();   // 0x0000000140EC26B0
};

struct Entry_140FFE190;
// A counted reference to a pool entry.
struct Ref_140FFE190
{
    Entry_140FFE190* pEntry;

    ~Ref_140FFE190();
};

struct Allocator_140FFE190
{
    Ref_140FFE190 sub_0000000140FFE190(Pool_140EC26B0* pFirst);   // 0x0000000140FFE190
};

// Builds a pool, or returns null when there is no memory.
static __forceinline Pool_140EC26B0* NewPool_140FFE070()
{
    void* pMemory = Alloc_140FFE070(sizeof(Pool_140EC26B0), 0x80);
    if (pMemory)
        return new (pMemory) Pool_140EC26B0;
    return nullptr;
}

template <class T>
struct Span_140FFE070
{
    T* pItems;
};

template <class T>
static __forceinline T& At_140FFE070(T* pItems, unsigned int nIndex)
{
    Span_140FFE070<T> tSpan;
    tSpan.pItems = pItems;
    const Span_140FFE070<T>& rSpan = tSpan;
    return rSpan.pItems[nIndex];
}

// Entry pools: one shared behind a lock, and one for each registered thread, built on first use.
struct Pools_140FFE070
{
    CRITICAL_SECTION tSection;              // 0x00
    Pool_140EC26B0 tShared;                 // 0x28
    Pool_140EC26B0** ppThreadPools;         // 0x1a160
    unsigned int nThreadPools;              // 0x1a168

    Ref_140FFE190 sub_0000000140FFE070();
};

// The calling thread's slot in the table of registered threads.
static __forceinline Index_140FFE070 GetThreadSlot_140FFE070()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141CF8314 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141D3AFD0[i].nThreadId == nThreadId)
                return Index_140FFE070{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_140FFE070*)&g_0000000141C48F60);
}

// Takes an entry from the calling thread's pool, or from the shared one under its lock.
// 0x0000000140FFE070
Ref_140FFE190 Pools_140FFE070::sub_0000000140FFE070()
{
    const Index_140FFE070 tSlot = GetThreadSlot_140FFE070();
    if (tSlot.nValue < nThreadPools)
    {
        if (ppThreadPools[tSlot.nValue] || (ppThreadPools[tSlot.nValue] = NewPool_140FFE070()))
            return reinterpret_cast<Allocator_140FFE190*>(this)->sub_0000000140FFE190(At_140FFE070(ppThreadPools, tSlot.nValue));
    }
    Lock_140FFE070 tLock(&tSection);
    return reinterpret_cast<Allocator_140FFE190*>(this)->sub_0000000140FFE190(&tShared);
}
