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

unsigned int sub_0000000141585EC0(unsigned int nNew, unsigned int nMask);   // 0x0000000141585EC0
// iblis: differs _controlfp: the new control word and the mask, returning the old word

struct Slot_1407FE770
{
    unsigned long long a;
    unsigned long long b;
    unsigned long long c;
};

typedef void (*Hook_1407FE770)();
extern Hook_1407FE770 g_0000000141DE8070;   // 0x0000000141DE8070
extern Hook_1407FE770 g_0000000141DE8078;   // 0x0000000141DE8078
extern CRITICAL_SECTION g_0000000141E2AE98;   // 0x0000000141E2AE98
extern Slot_1407FE770* g_0000000141E2A280;   // 0x0000000141E2A280
// iblis: differs the same object, seen through the types this unit names
extern Slot_1407FE770 g_0000000141E2A268;   // 0x0000000141E2A268
extern int g_0000000141E2AE90;   // 0x0000000141E2AE90
extern unsigned int g_0000000141E2AE94;   // 0x0000000141E2AE94
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the same object, seen through the types this unit names

struct Lock_1407FE770
{
    CRITICAL_SECTION* pSection;
    explicit Lock_1407FE770(CRITICAL_SECTION* pNew) : pSection(pNew) { EnterCriticalSection(pSection); }
    ~Lock_1407FE770() { LeaveCriticalSection(pSection); }
};

class Worker_1407FE770
{
public:
    virtual void Unk00();
    virtual void Exit();        // +0x08

    char pad0x08[0x08];
    unsigned int nSlot;         // 0x10
    char pad0x14[0x38];
    bool bBusy;                 // 0x4C
};

// 0x00000001407FE770
unsigned int sub_00000001407FE770(Worker_1407FE770* pWorker)
{
    // non-original: the value held in a class of one member, which settles the registers
    struct ControlWord_1407FE770 { unsigned int v; }; ControlWord_1407FE770 tControl; tControl.v = _mm_getcsr();
    _mm_setcsr(0x8040 | tControl.v);
    unsigned int nControl = sub_0000000141585EC0(0, 0);
    sub_0000000141585EC0(0x8001F, 0x8001F);

    if (g_0000000141DE8070)
        g_0000000141DE8070();
    pWorker->Exit();
    if (g_0000000141DE8078)
        g_0000000141DE8078();

    // non-original: the value held in a class of one member, which settles the registers
    struct SlotIndex_1407FE770 { unsigned int v; }; SlotIndex_1407FE770 tSlotIndex; tSlotIndex.v = pWorker->nSlot; unsigned int nSlot = tSlotIndex.v;
    {
        Lock_1407FE770 tLock(&g_0000000141E2AE98);
        g_0000000141E2A280[nSlot] = g_0000000141E2A268;
        --g_0000000141E2AE90;
        g_0000000141E2AE94 = nSlot < g_0000000141E2AE94 ? nSlot : g_0000000141E2AE94;
    }
    pWorker->nSlot = (*(unsigned int*)&g_0000000141D38140);
    pWorker->bBusy = false;

    _clearfp();
    sub_0000000141585EC0(nControl, 0x8001F);
    _mm_setcsr(ArgValue_E(tControl.v));
    return 0;
}
