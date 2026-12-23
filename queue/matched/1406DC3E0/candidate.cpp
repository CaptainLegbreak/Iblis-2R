#include <new>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);

// The vtables of the registry itself and, inferred, of its base. The two tables are identical, so the link folded them into
// one at 0x000000014173CB78; the original sets the pointer once in each constructor and loads that same address twice.
extern void* g_000000014173CB78[];   // 0x000000014173CB78
extern void* g_000000014173CB78_Base[];   // 0x000000014173CB78

// A lockable registry: two pointers and a count, guarded by an SRW lock.
struct RegistryBase_1406DC3E0
{
    const void* pVtbl;      // 0x00
    void* pFirst;           // 0x08
    void* pLast;            // 0x10
    void* pEnd;             // 0x18

    RegistryBase_1406DC3E0() : pVtbl(g_000000014173CB78_Base), pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
};

struct Registry_1406DC3E0 : RegistryBase_1406DC3E0
{
    void* pUnknown20;       // 0x20
    _RTL_SRWLOCK tLock;     // 0x28

    Registry_1406DC3E0()
    {
        InitializeSRWLock(&tLock);
        pVtbl = g_000000014173CB78;
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler puts the constructor's first stores in the image data, where the original makes them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit,
// 0x00000001415B9620, which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B9620();   // 0x00000001415B9620
// The registry, by its first field, the vtable pointer, as the recorded destructor declares it.
typedef void (*sub_00000001415B9620_Fn)();
extern sub_00000001415B9620_Fn g_00000001420649C0;   // 0x00000001420649C0
extern int g_00000001420649F0;   // 0x00000001420649F0

// Returns the registry, made on the first call.
// 0x00000001406DC3E0
Registry_1406DC3E0* sub_00000001406DC3E0()
{
    if (g_00000001420649F0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_00000001420649F0);
        if (g_00000001420649F0 == -1)
        {
            new (&g_00000001420649C0) Registry_1406DC3E0();
            atexit(sub_00000001415B9620);
            crt::_Init_thread_footer(&g_00000001420649F0);
        }
    }
    return reinterpret_cast<Registry_1406DC3E0*>(&g_00000001420649C0);
}
