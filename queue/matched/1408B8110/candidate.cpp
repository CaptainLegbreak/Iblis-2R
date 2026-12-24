// Drops one reference to a shared object: the last one destroys it and frees it through the installed free hook, or the default free.

#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001408B8110
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;   // 0x08
};

// 0x00000001408B8110
void sub_00000001408B8110(void* pThis, Shared_00000001408B8110** ppShared)
{
    Shared_00000001408B8110* pShared = *ppShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}
