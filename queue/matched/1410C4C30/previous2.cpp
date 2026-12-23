extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct RefCounted_1410C4C30
{
    virtual void Destroy(int nFlags);
    long nRefs;                     // 0x08
};

// An object paired with the function to call on it.
struct Delegate_140FB5CD0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};

struct sub_00000001407EBCF0_Obj
{
    char pad0x00[0x138];
    char tListeners[0x08];          // 0x138
};

extern sub_00000001407EBCF0_Obj* g_0000000141DEA0B8;   // 0x0000000141DEA0B8
// iblis: differs the same registry object; this unit reads the members it uses, the other unit names it by its one call
extern const char g_00000001417BD020[];   // 0x00000001417BD020
extern const char g_0000000141718768[];   // 0x0000000141718768
void sub_00000001407FEB20(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001407FEB20
void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0

struct Object_1410C4C30
{
    const void* pVtbl;              // 0x00
    RefCounted_1410C4C30* pShared;  // 0x08
};

// Destructor: stops listening to the registry, drops its reference to the shared object, then restores the base vtable.
// 0x00000001410C4C30
void sub_00000001410C4C30(Object_1410C4C30* pThis)
{
    pThis->pVtbl = g_00000001417BD020;
    Delegate_140FB5CD0 tDelegate;
    tDelegate.pfnCallback = reinterpret_cast<void (*)()>(sub_00000001407FEB20);
    tDelegate.pObject = sub_00000001403264A0(pThis);
    sub_00000001409443A0(g_0000000141DEA0B8->tListeners, &tDelegate);
    RefCounted_1410C4C30* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    pThis->pVtbl = g_0000000141718768;
}
