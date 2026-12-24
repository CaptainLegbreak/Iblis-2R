// Creates the ref-counted table object (0x450 bytes): 0x80 empty slots, three cleared fields and its lock, and
// returns it in pResult with one reference held (null when the allocation fails).
#include <intrin.h>

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x140772820, 0x140797890)

inline void* Alloc_1408BAAF0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

struct _RTL_CRITICAL_SECTION { void* pDebugInfo; long nLockCount; long nRecursionCount; void* hOwningThread; void* hLockSemaphore; unsigned long long nSpinCount; };
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(_RTL_CRITICAL_SECTION* pSection, unsigned long nSpinCount);

class sub_0000000140772850
{
public:
    sub_0000000140772850();   // 0x0000000140772850

    long long m_nValue;                   // +0x00
};

#include <new>

extern const char g_000000014166FFD0[];   // 0x000000014166FFD0

// The ref-counted header: vtable and the two counts.
struct RefCounted_1408BAAF0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C

    RefCounted_1408BAAF0()
    {
        nRefs = 0;
        n0C = 0;
        pVtbl = g_000000014166FFD0;
    }
};

struct Table_1408BAAF0 : RefCounted_1408BAAF0
{
    sub_0000000140772850 aSlots[0x80];      // 0x10
    void* p410;                             // 0x410
    void* p418;                             // 0x418
    int n420;                               // 0x420
    _RTL_CRITICAL_SECTION tLock;            // 0x428

    Table_1408BAAF0()
    {
        p410 = nullptr;
        p418 = nullptr;
        n420 = 0;
        InitializeCriticalSectionAndSpinCount(&tLock, 0x20);
    }
};

struct TableRef_1408BAAF0
{
    Table_1408BAAF0* pTable;
};

// 0x00000001408BAAF0
TableRef_1408BAAF0* sub_00000001408BAAF0(TableRef_1408BAAF0* pResult)
{
    void* pMemory = Alloc_1408BAAF0(sizeof(Table_1408BAAF0), 8);
    if (pMemory)
    {
        Table_1408BAAF0* pTable = new (pMemory) Table_1408BAAF0();
        pResult->pTable = pTable;
        _InterlockedIncrement(&pTable->nRefs);
    }
    else
    {
        pResult->pTable = nullptr;
    }
    return pResult;
}
