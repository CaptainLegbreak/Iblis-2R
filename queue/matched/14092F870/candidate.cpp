extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Counted_000000014092F870;

struct VTable_000000014092F870
{
    void (*pfDestroy)(Counted_000000014092F870* pThis, int nFlags);
};

// A reference-counted object with a use and a weak count.
struct Counted_000000014092F870
{
    const VTable_000000014092F870* pVtbl;   // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

extern const VTable_000000014092F870 g_000000014175D828;   // 0x000000014175D828

// Makes a counted object, takes a reference to it and drops it again, destroying and freeing it.
// 0x000000014092F870
void sub_000000014092F870()
{
    Counted_000000014092F870* p;
    if (g_0000000141DE7268)
        p = (Counted_000000014092F870*)g_0000000141DE7268(16, 8, 0);
    else
        p = (Counted_000000014092F870*)sub_00000001407E2F70(16, 8, 0);
    if (p)
    {
        p->nUses = 0;
        p->nWeaks = 0;
        p->pVtbl = &g_000000014175D828;
        _InterlockedIncrement(&p->nUses);
        if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->pVtbl->pfDestroy(p, 0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
}
