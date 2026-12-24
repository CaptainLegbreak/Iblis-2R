#include <new>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void InitializeSRWLock(_RTL_SRWLOCK* pLock);

// The vtables of the registry itself and, inferred, of its base. The two tables are identical, so the link folded them into
// one at 0x000000014164FF08; the original sets the pointer once in each constructor and loads that same address twice.
extern void* g_000000014164FF08[];   // 0x000000014164FF08
extern void* g_000000014164FF08_Base[];   // 0x000000014164FF08

// A lockable registry: two pointers and a count, guarded by an SRW lock.
struct RegistryBase_14066C7B0
{
    const void* pVtbl;      // 0x00
    void* pFirst;           // 0x08
    void* pLast;            // 0x10
    void* pEnd;             // 0x18

    RegistryBase_14066C7B0() : pVtbl(g_000000014164FF08_Base), pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
};

struct Registry_14066C7B0 : RegistryBase_14066C7B0
{
    void* pUnknown20;       // 0x20
    _RTL_SRWLOCK tLock;     // 0x28

    Registry_14066C7B0()
    {
        InitializeSRWLock(&tLock);
        pVtbl = g_000000014164FF08;
    }
};

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler puts the constructor's first stores in the image data, where the original makes them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit,
// 0x000000014152AEB0, which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_000000014152AEB0();   // 0x000000014152AEB0
// The registry, by its first field, the vtable pointer, as the recorded destructor declares it.
typedef void (*sub_000000014152AEB0_Fn)();
extern sub_000000014152AEB0_Fn g_0000000141F753F0;   // 0x0000000141F753F0
extern int g_0000000141F75420;   // 0x0000000141F75420

// Returns the registry, made on the first call.
// 0x000000014066C7B0
Registry_14066C7B0* sub_000000014066C7B0()
{
    if (g_0000000141F75420 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F75420);
        if (g_0000000141F75420 == -1)
        {
            new (&g_0000000141F753F0) Registry_14066C7B0();
            atexit(sub_000000014152AEB0);
            crt::_Init_thread_footer(&g_0000000141F75420);
        }
    }
    return reinterpret_cast<Registry_14066C7B0*>(&g_0000000141F753F0);
}
