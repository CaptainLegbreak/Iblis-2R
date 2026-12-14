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

inline void ReleaseShared(Shared_0000000140614050** ppShared)
{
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

struct Object_140F0A5F0
{
    unsigned char pad00[0x60];
    Shared_0000000140614050* pShared;   // 0x60
    unsigned char pad68[0x88 - 0x68];
    void* p88;                          // 0x88
    void* p90;                          // 0x90
    void* p98;                          // 0x98
};

void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

// Drops the shared object, clears three fields, then runs the base reset.
// 0x0000000140FA2340
void sub_0000000140FA2340(Object_140F0A5F0* pThis)
{
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared)
    {
        pThis->pShared = nullptr;
        ReleaseShared(&pShared);
    }
    pThis->p88 = nullptr;
    pThis->p90 = nullptr;
    pThis->p98 = nullptr;
    sub_0000000140F0A5F0(pThis);
}
