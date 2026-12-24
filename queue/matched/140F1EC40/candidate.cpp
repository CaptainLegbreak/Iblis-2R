extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_00000001416C9880[];   // 0x00000001416C9880
struct Object_140EE4990;
void sub_0000000140EE4990(Object_140EE4990* pThis);   // 0x0000000140EE4990

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

struct Object_0000000140F1EC40
{
    void** volatile pVtbl;                // +0x000, volatile keeps the vtable store ahead of the member release
    char pad008[0x138 - 8];
    Shared_00000001405A5060* volatile pShared;   // +0x138
};

// 0x0000000140F1EC40
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis)
{
    pThis->pVtbl = g_00000001416C9880;
    Shared_00000001405A5060* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
    sub_0000000140EE4990((Object_140EE4990*)pThis);
}
