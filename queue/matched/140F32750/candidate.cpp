extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F32750
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

extern const char g_00000001416CB9B0[];   // 0x00000001416CB9B0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

void ReleaseShared_140F32750(Shared_140F32750* pShared, long nMinusOne);
static inline void ReleaseShared_140FB6A80Body(Shared_140F32750* pShared, long nMinusOne)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, nMinusOne) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

struct Object_140F32750
{
    const void* volatile pVtbl;             // 0x00
    char pad08[0x48];
    Shared_140F32750* pAt50;                 // 0x50
    Shared_140F32750* pAt58;                 // 0x58
    char pad60[0x08];
    Shared_140F32750* volatile pAt68;        // 0x68
};

// Non-deleting destructor partner: releases the shared references at 0x68, 0x58 and 0x50, installs the base
// vtable and runs the base destructor at 0x18.
// 0x0000000140F32750
void sub_0000000140F32750(Object_140F32750* pThis)
{
    long nMinusOne = -1;
    pThis->pVtbl = g_00000001416CB9B0;
    ReleaseShared_140FB6A80Body(pThis->pAt68, nMinusOne);
    ReleaseShared_140FB6A80Body(pThis->pAt58, nMinusOne);
    ReleaseShared_140FB6A80Body(pThis->pAt50, nMinusOne);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(reinterpret_cast<char*>(pThis) + 0x18);
}
