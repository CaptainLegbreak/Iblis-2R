// Scalar deleting destructor: stops listening to the global manager's event at +0x138, drops the shared resource at
// +0x58 (destroying and freeing it on the last release), then frees the object when bit 0 is set.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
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
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs callers pass the flags argument in edx, which the tree's one-argument definition ignores
inline void FreeMemory_140F6DCE0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140F6E1C0();   // 0x0000000140F6E1C0
struct Delegate_140F319A0
{
    void* pObject;                  // 0x00
    void (*pfnCallback)();          // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
struct sub_000000014077ABD0_Obj
{
    char aUnk000[0x138];
    char tListeners[0x8];                   // 0x138
};
extern sub_000000014077ABD0_Obj* g_0000000141CFAEB0;   // 0x0000000141CFAEB0
struct Resource_140F6DCE0
{
    virtual ~Resource_140F6DCE0();
    volatile long nRefs;                    // 0x08
};
extern const char g_00000001416CCD70[];   // 0x00000001416CCD70
struct Object_140F6DCE0
{
    const void* pVtbl;                      // 0x00
    char aUnk08[0x50];
    Resource_140F6DCE0* pResource;          // 0x58
};
// 0x0000000140F6DCE0
Object_140F6DCE0* sub_0000000140F6DCE0(Object_140F6DCE0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001416CCD70;
    Delegate_140F319A0 tDelegate;
    tDelegate.pfnCallback = sub_0000000140F6E1C0;
    tDelegate.pObject = sub_00000001402DCFB0(pThis);
    sub_00000001408D2A70(g_0000000141CFAEB0->tListeners, &tDelegate);
    Resource_140F6DCE0* pResource = pThis->pResource;
    if (pResource && _InterlockedExchangeAdd(&pResource->nRefs, -1) == 1)
    {
        pResource->~Resource_140F6DCE0();
        FreeMemory_140F6DCE0(pResource);
    }
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
