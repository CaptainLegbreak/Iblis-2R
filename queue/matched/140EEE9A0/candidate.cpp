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

struct Releasable_140EEE9A0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;   // 0x08
};

void sub_000000014077BBD0(void* pThis);   // 0x000000014077BBD0

extern const char g_00000001416C41B8[];   // 0x00000001416C41B8
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void ReleaseShared_140EEE9A0(Shared_00000001405A5060* pShared)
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

struct Object_140EEE9A0
{
    void** volatile pVtbl;                      // 0x000
    char pad008[0x018 - 0x008];
    char aBase18[0x050 - 0x018];                // 0x018
    Shared_00000001405A5060* pFirst;            // 0x050
    Releasable_140EEE9A0* pRef;                 // 0x058
    Shared_00000001405A5060* volatile pLast;    // 0x060, volatile keeps the vtable store ahead of the member release
};

// Destructor: releases the shared members at 0x60, 0x58 and 0x50, resets the vtable and runs the base destructor.
// 0x0000000140EEE9A0
void sub_0000000140EEE9A0(Object_140EEE9A0* pThis)
{
    pThis->pVtbl = (void**)g_00000001416C41B8;
    ReleaseShared_140EEE9A0(pThis->pLast);
    Releasable_140EEE9A0* pRef = pThis->pRef;
    if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        pRef->Release();
    ReleaseShared_140EEE9A0(pThis->pFirst);
    pThis->pVtbl = (void**)((char*)g_0000000141668FC0);
    sub_000000014077BBD0(pThis->aBase18);
}
