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

inline void ReleaseShared(Shared_00000001405A5060** ppShared)
{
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

struct Object_140E862C0
{
    unsigned char pad00[0x60];
    Shared_00000001405A5060* pShared;   // 0x60
    unsigned char pad68[0x88 - 0x68];
    void* p88;                          // 0x88
    void* p90;                          // 0x90
    void* p98;                          // 0x98
};

void sub_0000000140E862C0(Object_140E862C0* pThis);   // 0x0000000140E862C0

// Drops the shared object, clears three fields, then runs the base reset.
// 0x0000000140F1E010
void sub_0000000140F1E010(Object_140E862C0* pThis)
{
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared)
    {
        pThis->pShared = nullptr;
        ReleaseShared(&pShared);
    }
    pThis->p88 = nullptr;
    pThis->p90 = nullptr;
    pThis->p98 = nullptr;
    sub_0000000140E862C0(pThis);
}
