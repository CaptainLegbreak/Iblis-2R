extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Object_140E862C0;
void sub_0000000140E862C0(Object_140E862C0* pThis);   // 0x0000000140E862C0

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140EFCA40
{
    char pad000[0x60];
    void* volatile p60;                           // +0x060
    void* p68;                            // +0x068
    void* volatile p70;                           // +0x070
    Shared_00000001405A5060* volatile pShared;   // +0x078
};

// 0x0000000140EFCA40
void sub_0000000140EFCA40(Object_0000000140EFCA40* pThis)
{
    pThis->p60 = 0;
    pThis->p70 = 0;
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared)
        pThis->pShared = 0;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    sub_0000000140E862C0(reinterpret_cast<Object_140E862C0*>(pThis));
}
