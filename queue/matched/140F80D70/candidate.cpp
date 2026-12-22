extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Object_140F0A5F0;
void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140F80D70
{
    char pad000[0x60];
    void* volatile p60;                           // +0x060
    void* p68;                            // +0x068
    void* volatile p70;                           // +0x070
    Shared_0000000140614050* volatile pShared;   // +0x078
};

// 0x0000000140F80D70
void sub_0000000140F80D70(Object_0000000140F80D70* pThis)
{
    pThis->p60 = 0;
    pThis->p70 = 0;
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared)
        pThis->pShared = 0;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    sub_0000000140F0A5F0(reinterpret_cast<Object_140F0A5F0*>(pThis));
}
