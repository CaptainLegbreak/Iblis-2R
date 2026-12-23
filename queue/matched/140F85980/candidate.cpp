extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Releasable_140F85980
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70

extern void* g_00000001417B37D8[];   // 0x00000001417B37D8
extern void* g_00000001417B3888[];   // 0x00000001417B3888
extern const char g_00000001417B37C8[];   // 0x00000001417B37C8

inline void ReleaseShared_140F85980(Shared_0000000140614050* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

struct Object_140F85980
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x140 - 0x008];
    void** volatile pSecondVtbl;                // 0x140
    char pad148[0x1B8 - 0x148];
    Shared_0000000140614050* pFirst;            // 0x1B8
    char pad1C0[0x1D0 - 0x1C0];
    Releasable_140F85980* pRef;                 // 0x1D0
    char pad1D8[0x258 - 0x1D8];
    Shared_0000000140614050* volatile pLast;    // 0x258, volatile keeps the vtable stores ahead of the member release
};

// Destructor: releases the shared members at 0x258, 0x1D0 and 0x1B8, resets the second base's vtable and runs the
// base destructor.
// 0x0000000140F85980
void sub_0000000140F85980(Object_140F85980* pThis)
{
    pThis->pVtbl = g_00000001417B37D8;
    pThis->pSecondVtbl = g_00000001417B3888;
    ReleaseShared_140F85980(pThis->pLast);
    Releasable_140F85980* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    ReleaseShared_140F85980(pThis->pFirst);
    pThis->pSecondVtbl = (void**)((char*)g_00000001417B37C8);
    sub_0000000140FA2F70((Object_0000000140FA2F70*)pThis);
}
