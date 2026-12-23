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
struct Index_141082340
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

inline void* Alloc_141082340(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct Lock_141082340
{
    CRITICAL_SECTION* pSection;

    __forceinline explicit Lock_141082340(CRITICAL_SECTION* pTheSection) : pSection(pTheSection) { EnterCriticalSection(pSection); }
    __forceinline ~Lock_141082340() { LeaveCriticalSection(pSection); }
};

struct Pool_140F469E0
{
    char a[0x1a138];

    Pool_140F469E0();   // 0x0000000140F469E0
};

struct Entry_141082460;
// A counted reference to a pool entry.
struct Ref_141082460
{
    Entry_141082460* pEntry;

    ~Ref_141082460();
};

struct Allocator_141082460
{
    Ref_141082460 sub_0000000141082460(Pool_140F469E0* pFirst);   // 0x0000000141082460
};

// Builds a pool, or returns null when there is no memory.
static __forceinline Pool_140F469E0* NewPool_141082340()
{
    void* pMemory = Alloc_141082340(sizeof(Pool_140F469E0), 0x80);
    if (pMemory)
        return new (pMemory) Pool_140F469E0;
    return nullptr;
}

template <class T>
struct Span_141082340
{
    T* pItems;
};

template <class T>
static __forceinline T& At_141082340(T* pItems, unsigned int nIndex)
{
    Span_141082340<T> tSpan;
    tSpan.pItems = pItems;
    const Span_141082340<T>& rSpan = tSpan;
    return rSpan.pItems[nIndex];
}

// Entry pools: one shared behind a lock, and one for each registered thread, built on first use.
struct Pools_141082340
{
    CRITICAL_SECTION tSection;              // 0x00
    Pool_140F469E0 tShared;                 // 0x28
    Pool_140F469E0** ppThreadPools;         // 0x1a160
    unsigned int nThreadPools;              // 0x1a168

    Ref_141082460 sub_0000000141082340();
};

// The calling thread's slot in the table of registered threads.
static __forceinline Index_141082340 GetThreadSlot_141082340()
{
    const unsigned long nThreadId = GetCurrentThreadId();
    if (g_0000000141D70762 & (nThreadId != 0))
    {
        unsigned int i = 0;
        do
        {
            if (g_0000000141E2A280[i].nThreadId == nThreadId)
                return Index_141082340{i};
            ++i;
        } while (i < 0x80);
    }
    return (*(Index_141082340*)&g_0000000141D38140);
}

// Takes an entry from the calling thread's pool, or from the shared one under its lock.
// 0x0000000141082340
Ref_141082460 Pools_141082340::sub_0000000141082340()
{
    const Index_141082340 tSlot = GetThreadSlot_141082340();
    if (tSlot.nValue < nThreadPools)
    {
        if (ppThreadPools[tSlot.nValue] || (ppThreadPools[tSlot.nValue] = NewPool_141082340()))
            return reinterpret_cast<Allocator_141082460*>(this)->sub_0000000141082460(At_141082340(ppThreadPools, tSlot.nValue));
    }
    Lock_141082340 tLock(&tSection);
    return reinterpret_cast<Allocator_141082460*>(this)->sub_0000000141082460(&tShared);
}
