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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct sub_0000000140BC71E0_Callback;
using sub_0000000140BC71E0_Function=void(*)(void*,sub_0000000140BC71E0_Callback*);
struct sub_0000000140BC71E0_Callback {void* pUnk0x00;sub_0000000140BC71E0_Function pfnCall;void* pContext;};
int sub_0000000140BC7200(sub_0000000140BC71E0_Callback* p,sub_0000000140BC71E0_Function fn,void* context,unsigned stackSize); // 0x0000000140BC7200
bool sub_0000000140BCCFF0(void* pUnused, ...);   // 0x0000000140BCCFF0
// iblis: differs the caller tests the result of the tail-called report function
[[noreturn]] void sub_0000000140BD0500();   // 0x0000000140BD0500
// iblis: differs the fatal error handler never returns, so the caller ends in int3
int sub_00000001408211E0(void* p); // 0x00000001408211E0

extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* pAttributes, int bManualReset, int bInitialState, const char* szName);
extern "C" __declspec(dllimport) void __stdcall InitializeSRWLock(void* pSRWLock);

struct ResolverQueue_140821210
{
    void* pFirst;
    void* pLast;
    void* pEnd;
    void* pAllocator;
    ResolverQueue_140821210() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr), pAllocator(nullptr) {}
};
struct Resolver_140821210
{
    ResolverQueue_140821210 queue;
    void* hEvent;
    void* lock;
    bool bStop;
    sub_0000000140BC71E0_Callback thread;
    Resolver_140821210();
};
inline void* operator new(unsigned long long, void* p) noexcept { return p; }
inline Resolver_140821210::Resolver_140821210()
{
    hEvent = CreateEventA(nullptr, 0, 0, nullptr);
    if (!hEvent)
    {
        char unused;
        if (sub_0000000140BCCFF0(&unused))
            __debugbreak();
        sub_0000000140BD0500();
    }
    InitializeSRWLock(&lock);
    bStop = false;
    *(sub_0000000140BC71E0_Function volatile*)&thread.pfnCall = nullptr;
    *(void* volatile*)&thread.pContext = nullptr;
    thread.pUnk0x00 = nullptr;
    *(sub_0000000140BC71E0_Function volatile*)&thread.pfnCall = nullptr;
    thread.pContext = nullptr;
}
struct ResolverHost_140821210
{
    char gap[0x70];
    Resolver_140821210* pResolver;
};
extern ResolverHost_140821210* g_0000000141DEA290; // 0x0000000141DEA290
// iblis: differs this unit reaches the resolver pointer at +0x70 of the network state
extern volatile long g_0000000141E4AFC8; // 0x0000000141E4AFC8

// Starts the shared name resolver thread on first use.
// 0x0000000140821210
bool sub_0000000140821210()
{
    if (_InterlockedIncrement(&g_0000000141E4AFC8) > 1)
        return true;
    void* pMemory = GetAllocator()->Allocate(0x50, 0x10);
    Resolver_140821210* pResolver = pMemory ? new (pMemory) Resolver_140821210() : nullptr;
    g_0000000141DEA290->pResolver = pResolver;
    return sub_0000000140BC7200(&pResolver->thread, reinterpret_cast<sub_0000000140BC71E0_Function>(sub_00000001408211E0), pResolver, 0x10000) == 0;
}
