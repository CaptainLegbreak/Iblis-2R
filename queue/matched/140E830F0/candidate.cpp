// Drops the held reference; the last owner destroys the object and frees it through the free hook if one is set.

#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140E830F0
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

// 0x0000000140E830F0
void sub_0000000140E830F0(Shared_0000000140E830F0** ppShared)
{
    Shared_0000000140E830F0* pShared = *ppShared;
    if (!pShared)
    {
        return;
    }
    *ppShared = 0;
    if (_InterlockedExchangeAdd(&pShared->nRefs, -1) != 1)
    {
        return;
    }
    pShared->Destroy(0);
    if (g_0000000141CF8068)
    {
        g_0000000141CF8068(pShared, 0);
        return;
    }
    sub_0000000140771F10(pShared, 0);
}
