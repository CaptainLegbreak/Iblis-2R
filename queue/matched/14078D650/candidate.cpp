// A worker thread's exit: with denormals flushed and the x87/SSE exceptions masked, run the optional start hook,
// the worker's virtual exit, the optional end hook, then give the worker's slot back to the shared slot table (reset
// to the default entry, one fewer in use, the first free index lowered to it), mark the worker slotless and idle,
// and restore the floating-point state.
#include <intrin.h>
#include <xmmintrin.h>
#include <float.h>



// Non-original: the argument passed through an inline function, which settles the registers.
template<class T> __forceinline T ArgValue_E(T v) { return v; }
typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

unsigned int sub_00000001414F77A0(unsigned int nNew, unsigned int nMask);   // 0x00000001414F77A0
// iblis: differs _controlfp: the new control word and the mask, returning the old word

struct Slot_14078D650
{
    unsigned long long a;
    unsigned long long b;
    unsigned long long c;
};

typedef void (*Hook_14078D650)();
extern Hook_14078D650 g_0000000141CFAE80;   // 0x0000000141CFAE80
extern Hook_14078D650 g_0000000141CFAE88;   // 0x0000000141CFAE88
extern CRITICAL_SECTION g_0000000141D3BBE8;   // 0x0000000141D3BBE8
extern Slot_14078D650* g_0000000141D3AFD0;   // 0x0000000141D3AFD0
// iblis: differs the same object, seen through the types this unit names
extern Slot_14078D650 g_0000000141D3AFB8;   // 0x0000000141D3AFB8
extern int g_0000000141D3BBE0;   // 0x0000000141D3BBE0
extern unsigned int g_0000000141D3BBE4;   // 0x0000000141D3BBE4
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Lock_14078D650
{
    CRITICAL_SECTION* pSection;
    explicit Lock_14078D650(CRITICAL_SECTION* pNew) : pSection(pNew) { EnterCriticalSection(pSection); }
    ~Lock_14078D650() { LeaveCriticalSection(pSection); }
};

class Worker_14078D650
{
public:
    virtual void Unk00();
    virtual void Exit();        // +0x08

    char pad0x08[0x08];
    unsigned int nSlot;         // 0x10
    char pad0x14[0x38];
    bool bBusy;                 // 0x4C
};

// 0x000000014078D650
unsigned int sub_000000014078D650(Worker_14078D650* pWorker)
{
    // non-original: the value held in a class of one member, which settles the registers
    struct ControlWord_14078D650 { unsigned int v; }; ControlWord_14078D650 tControl; tControl.v = _mm_getcsr();
    _mm_setcsr(0x8040 | tControl.v);
    unsigned int nControl = sub_00000001414F77A0(0, 0);
    sub_00000001414F77A0(0x8001F, 0x8001F);

    if (g_0000000141CFAE80)
        g_0000000141CFAE80();
    pWorker->Exit();
    if (g_0000000141CFAE88)
        g_0000000141CFAE88();

    // non-original: the value held in a class of one member, which settles the registers
    struct SlotIndex_14078D650 { unsigned int v; }; SlotIndex_14078D650 tSlotIndex; tSlotIndex.v = pWorker->nSlot; unsigned int nSlot = tSlotIndex.v;
    {
        Lock_14078D650 tLock(&g_0000000141D3BBE8);
        g_0000000141D3AFD0[nSlot] = g_0000000141D3AFB8;
        --g_0000000141D3BBE0;
        g_0000000141D3BBE4 = nSlot < g_0000000141D3BBE4 ? nSlot : g_0000000141D3BBE4;
    }
    pWorker->nSlot = (*(unsigned int*)&g_0000000141C48F60);
    pWorker->bBusy = false;

    _clearfp();
    sub_00000001414F77A0(nControl, 0x8001F);
    _mm_setcsr(ArgValue_E(tControl.v));
    return 0;
}
