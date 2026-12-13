extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_00000001417AFD20[];   // 0x00000001417AFD20

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Holder_140F15D10
{
    void** pVtbl;                        // 0x00
    char _unk0x08[0x10];
    Shared_0000000140614050* pShared;    // 0x18
};

// 0x0000000140F15D10
void sub_0000000140F15D10(Holder_140F15D10* pThis)
{
    pThis->pVtbl = g_00000001417AFD20;
    Shared_0000000140614050** ppShared = &pThis->pShared;
    Shared_0000000140614050* pShared = *ppShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}
