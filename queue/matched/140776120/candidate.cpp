
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
extern const char g_0000000141668698[];   // 0x0000000141668698

struct Counted_140776120
{
    virtual ~Counted_140776120();
    long volatile nRefs;            // 0x08
};

inline void FreeMemory_140776120(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Holder_140776120
{
    const void* pVtbl;              // 0x00
    void* _unk08;                   // 0x08
    Counted_140776120* pShared;     // 0x10
    void* pBuffer;                  // 0x18
};

// 0x0000000140776120
void sub_0000000140776120(Holder_140776120* pThis)
{
    pThis->pVtbl = g_0000000141668698;
    if (pThis->pBuffer)
    {
        FreeMemory_140776120(pThis->pBuffer);
        pThis->pBuffer = 0;
    }
    Counted_140776120* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->~Counted_140776120();
        FreeMemory_140776120(pShared);
    }
}
