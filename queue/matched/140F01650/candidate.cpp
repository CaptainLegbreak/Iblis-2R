extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Releasable_140F01650
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

struct Object_0000000140F1EC40;
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis);   // 0x0000000140F1EC40

extern void* g_00000001416C61D0[];   // 0x00000001416C61D0
extern void* g_00000001416C6258[];   // 0x00000001416C6258
extern const char g_00000001416C61C0[];   // 0x00000001416C61C0

inline void ReleaseShared_140F01650(Shared_00000001405A5060* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Object_140F01650
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x140 - 0x008];
    void** volatile pSecondVtbl;                // 0x140
    char pad148[0x1B8 - 0x148];
    Shared_00000001405A5060* pFirst;            // 0x1B8
    char pad1C0[0x1D0 - 0x1C0];
    Releasable_140F01650* pRef;                 // 0x1D0
    char pad1D8[0x258 - 0x1D8];
    Shared_00000001405A5060* volatile pLast;    // 0x258, volatile keeps the vtable stores ahead of the member release
};

// Destructor: releases the shared members at 0x258, 0x1D0 and 0x1B8, resets the second base's vtable and runs the
// base destructor.
// 0x0000000140F01650
void sub_0000000140F01650(Object_140F01650* pThis)
{
    pThis->pVtbl = g_00000001416C61D0;
    pThis->pSecondVtbl = g_00000001416C6258;
    ReleaseShared_140F01650(pThis->pLast);
    Releasable_140F01650* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    ReleaseShared_140F01650(pThis->pFirst);
    pThis->pSecondVtbl = (void**)((char*)g_00000001416C61C0);
    sub_0000000140F1EC40((Object_0000000140F1EC40*)pThis);
}
