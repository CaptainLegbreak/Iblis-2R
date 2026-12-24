extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_00000001416C2720[];   // 0x00000001416C2720

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Holder_140E919E0
{
    void** pVtbl;                        // 0x00
    char _unk0x08[0x10];
    Shared_00000001405A5060* pShared;    // 0x18
};

// 0x0000000140E919E0
void sub_0000000140E919E0(Holder_140E919E0* pThis)
{
    pThis->pVtbl = g_00000001416C2720;
    Shared_00000001405A5060** ppShared = &pThis->pShared;
    Shared_00000001405A5060* pShared = *ppShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}
