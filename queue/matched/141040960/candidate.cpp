extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct RefCounted_141040960
{
    virtual void Destroy(int nFlags);
    long nRefs;                     // 0x08
};

// An object paired with the function to call on it.
struct Delegate_140F319A0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};

struct sub_000000014077ABD0_Obj
{
    char pad0x00[0x138];
    char tListeners[0x08];          // 0x138
};

extern sub_000000014077ABD0_Obj* g_0000000141CFAEB0;   // 0x0000000141CFAEB0
extern const char g_00000001416CFA48[];   // 0x00000001416CFA48
extern const char g_000000014162BF30[];   // 0x000000014162BF30
void sub_000000014078DA00(char* pThis, void* p2, void* p3, void* p4);   // 0x000000014078DA00
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70

struct Object_141040960
{
    const void* pVtbl;              // 0x00
    RefCounted_141040960* pShared;  // 0x08
};

// Destructor: stops listening to the registry, drops its reference to the shared object, then restores the base vtable.
// 0x0000000141040960
void sub_0000000141040960(Object_141040960* pThis)
{
    pThis->pVtbl = g_00000001416CFA48;
    Delegate_140F319A0 tDelegate;
    tDelegate.pfnCallback = reinterpret_cast<void (*)()>(sub_000000014078DA00);
    tDelegate.pObject = sub_00000001402DCFB0(pThis);
    sub_00000001408D2A70(g_0000000141CFAEB0->tListeners, &tDelegate);
    RefCounted_141040960* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    pThis->pVtbl = g_000000014162BF30;
}
