extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_00000001417B6998[];   // 0x00000001417B6998
struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140F9CF70
{
    void** volatile pVtbl;                // +0x000, volatile keeps the vtable store ahead of the member release
    char pad008[0x148 - 8];
    Shared_0000000140614050* volatile pShared;   // +0x148
};

// 0x0000000140F9CF70
void sub_0000000140F9CF70(Object_0000000140F9CF70* pThis)
{
    pThis->pVtbl = g_00000001417B6998;
    Shared_0000000140614050* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
    sub_0000000140FA2F70(reinterpret_cast<Object_0000000140FA2F70*>(pThis));
}
