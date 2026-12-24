#include <intrin.h>
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct sub_0000000140B4CD70_Callback;
using sub_0000000140B4CD70_Function=void(*)(void*,sub_0000000140B4CD70_Callback*);
struct sub_0000000140B4CD70_Callback {void* pUnk0x00;sub_0000000140B4CD70_Function pfnCall;void* pContext;};
int sub_0000000140B4CD90(sub_0000000140B4CD70_Callback* p,sub_0000000140B4CD70_Function fn,void* context,unsigned stackSize); // 0x0000000140B4CD90
bool sub_0000000140B52C50(void* pUnused, ...);   // 0x0000000140B52C50
// iblis: differs the caller tests the result of the tail-called report function
[[noreturn]] void sub_0000000140B55910();   // 0x0000000140B55910
// iblis: differs the fatal error handler never returns, so the caller ends in int3
int sub_00000001407B00C0(void* p); // 0x00000001407B00C0

extern "C" __declspec(dllimport) void* __stdcall CreateEventW(void* pAttributes, int bManualReset, int bInitialState, const wchar_t* szName);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);

struct ResolverQueue_1407B00F0
{
    void* pFirst;
    void* pLast;
    void* pEnd;
    void* pAllocator;
    ResolverQueue_1407B00F0() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr), pAllocator(nullptr) {}
};
struct Resolver_1407B00F0
{
    ResolverQueue_1407B00F0 queue;
    void* hEvent;
    void* lock;
    bool bStop;
    sub_0000000140B4CD70_Callback thread;
    Resolver_1407B00F0();
};
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
inline Resolver_1407B00F0::Resolver_1407B00F0()
{
    hEvent = CreateEventW(nullptr, 0, 0, nullptr);
    if (!hEvent)
    {
        char unused;
        if (sub_0000000140B52C50(&unused))
            __debugbreak();
        sub_0000000140B55910();
    }
    InitializeSRWLock(&lock);
    bStop = false;
    *(sub_0000000140B4CD70_Function volatile*)&thread.pfnCall = nullptr;
    *(void* volatile*)&thread.pContext = nullptr;
    thread.pUnk0x00 = nullptr;
    *(sub_0000000140B4CD70_Function volatile*)&thread.pfnCall = nullptr;
    thread.pContext = nullptr;
}
struct Network_14074FB60
{
    char gap[0x70];
    Resolver_1407B00F0* pResolver;
};
extern Network_14074FB60* g_0000000141CFB088; // 0x0000000141CFB088
extern volatile long g_0000000141D5BD18; // 0x0000000141D5BD18

// Starts the shared name resolver thread on first use.
// 0x00000001407B00F0
bool sub_00000001407B00F0()
{
    if (_InterlockedIncrement(&g_0000000141D5BD18) > 1)
        return true;
    void* pMemory = GetAllocator()->Allocate(0x50, 0x10);
    Resolver_1407B00F0* pResolver = pMemory ? new (pMemory) Resolver_1407B00F0() : nullptr;
    g_0000000141CFB088->pResolver = pResolver;
    return sub_0000000140B4CD90(&pResolver->thread, reinterpret_cast<sub_0000000140B4CD70_Function>(sub_00000001407B00C0), pResolver, 0x10000) == 0;
}
