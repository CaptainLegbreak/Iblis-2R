extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140EEF4E0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0

extern const char g_00000001416C40C8[];   // 0x00000001416C40C8
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void ReleaseShared_140EEF4E0(Shared_140EEF4E0* pShared)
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

struct Object_140EEF4E0
{
    const void* volatile pVtbl;             // 0x00
    char pad08[0x10];
    char aAt18[1];                          // 0x18
    char pad19[0x37];
    Shared_140EEF4E0* pAt50;                // 0x50
    char pad58[0x18];
    Shared_140EEF4E0* volatile pAt70;                // 0x70
};

// Non-deleting destructor partner: releases the shared references at 0x70 and 0x50,
// installs the base vtable and runs the base destructor at 0x18.
// 0x0000000140EEF4E0
void sub_0000000140EEF4E0(Object_140EEF4E0* pThis)
{
    pThis->pVtbl = g_00000001416C40C8;
    ReleaseShared_140EEF4E0(pThis->pAt70);
    ReleaseShared_140EEF4E0(pThis->pAt50);
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(reinterpret_cast<char*>(pThis) + 0x18);
}
