// 0x0000000140EC4D20  releases what an object holds: frees its buffer at +0x20 (clearing the pointer), then drops
// its reference on the shared object at +0x08, destroying and freeing it when this was the last.

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

struct Shared_140EC4D20
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

struct Holder_140EC4D20
{
    void* pVtbl;                  // 0x00
    Shared_140EC4D20* pShared;    // 0x08
    char pad10[0x10];
    void* pBuffer;                // 0x20
};

inline void Free_140EC4D20(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// 0x0000000140EC4D20
void sub_0000000140EC4D20(Holder_140EC4D20* pHolder)
{
    if (pHolder->pBuffer)
    {
        Free_140EC4D20(pHolder->pBuffer);
        pHolder->pBuffer = nullptr;
    }
    Shared_140EC4D20* pShared = pHolder->pShared;
    if (pShared && _InterlockedDecrement(&pShared->nRefs) == 0)
    {
        pShared->Destroy(0);
        Free_140EC4D20(pShared);
    }
}
