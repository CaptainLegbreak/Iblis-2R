// 0x0000000140F49050  releases what an object holds: frees its buffer at +0x20 (clearing the pointer), then drops
// its reference on the shared object at +0x08, destroying and freeing it when this was the last.

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

extern "C" long _InterlockedDecrement(long volatile* pValue);
#pragma intrinsic(_InterlockedDecrement)

struct Shared_140F49050
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;   // 0x08
};

struct Holder_140F49050
{
    void* pVtbl;                  // 0x00
    Shared_140F49050* pShared;    // 0x08
    char pad10[0x10];
    void* pBuffer;                // 0x20
};

inline void Free_140F49050(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// 0x0000000140F49050
void sub_0000000140F49050(Holder_140F49050* pHolder)
{
    if (pHolder->pBuffer)
    {
        Free_140F49050(pHolder->pBuffer);
        pHolder->pBuffer = nullptr;
    }
    Shared_140F49050* pShared = pHolder->pShared;
    if (pShared && _InterlockedDecrement(&pShared->nRefs) == 0)
    {
        pShared->Destroy(0);
        Free_140F49050(pShared);
    }
}
