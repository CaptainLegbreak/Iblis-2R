// Creates the ref-counted table object (0x450 bytes): 0x80 empty slots, three cleared fields and its lock, and
// returns it in pResult with one reference held (null when the allocation fails).
#include <intrin.h>

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs the retry flag argument is unused by callers that pass nothing for it (as in 0x1407E3940, 0x1408089B0)

inline void* Alloc_14092C0C0(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

struct _RTL_CRITICAL_SECTION { void* pDebugInfo; long nLockCount; long nRecursionCount; void* hOwningThread; void* hLockSemaphore; unsigned long long nSpinCount; };
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(_RTL_CRITICAL_SECTION* pSection, unsigned long nSpinCount);

class sub_00000001407E3970
{
public:
    sub_00000001407E3970();   // 0x00000001407E3970

    long long m_nValue;                   // +0x00
};

#include <new>

extern const char g_000000014175CF00[];   // 0x000000014175CF00

// The ref-counted header: vtable and the two counts.
struct RefCounted_14092C0C0
{
    const void* pVtbl;                      // 0x00
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C

    RefCounted_14092C0C0()
    {
        nRefs = 0;
        n0C = 0;
        pVtbl = g_000000014175CF00;
    }
};

struct Table_14092C0C0 : RefCounted_14092C0C0
{
    sub_00000001407E3970 aSlots[0x80];      // 0x10
    void* p410;                             // 0x410
    void* p418;                             // 0x418
    int n420;                               // 0x420
    _RTL_CRITICAL_SECTION tLock;            // 0x428

    Table_14092C0C0()
    {
        p410 = nullptr;
        p418 = nullptr;
        n420 = 0;
        InitializeCriticalSectionAndSpinCount(&tLock, 0x20);
    }
};

struct TableRef_14092C0C0
{
    Table_14092C0C0* pTable;
};

// 0x000000014092C0C0
TableRef_14092C0C0* sub_000000014092C0C0(TableRef_14092C0C0* pResult)
{
    void* pMemory = Alloc_14092C0C0(sizeof(Table_14092C0C0), 8);
    if (pMemory)
    {
        Table_14092C0C0* pTable = new (pMemory) Table_14092C0C0();
        pResult->pTable = pTable;
        _InterlockedIncrement(&pTable->nRefs);
    }
    else
    {
        pResult->pTable = nullptr;
    }
    return pResult;
}
