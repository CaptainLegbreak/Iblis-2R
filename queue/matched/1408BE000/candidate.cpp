extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Counted_00000001408BE000;

struct VTable_00000001408BE000
{
    void (*pfDestroy)(Counted_00000001408BE000* pThis, int nFlags);
};

// A reference-counted object with a use and a weak count.
struct Counted_00000001408BE000
{
    const VTable_00000001408BE000* pVtbl;   // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

extern const VTable_00000001408BE000 g_0000000141670A38;   // 0x0000000141670A38

// Makes a counted object, takes a reference to it and drops it again, destroying and freeing it.
// 0x00000001408BE000
void sub_00000001408BE000()
{
    Counted_00000001408BE000* p;
    if (g_0000000141CF8060)
        p = (Counted_00000001408BE000*)g_0000000141CF8060(16, 8, 0);
    else
        p = (Counted_00000001408BE000*)sub_0000000140771E50(16, 8, 0);
    if (p)
    {
        p->nUses = 0;
        p->nWeaks = 0;
        p->pVtbl = &g_0000000141670A38;
        _InterlockedIncrement(&p->nUses);
        if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->pVtbl->pfDestroy(p, 0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
}
