extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
extern const char g_00000001417557C8[];   // 0x00000001417557C8

struct Counted_1407E7240
{
    virtual ~Counted_1407E7240();
    long volatile nRefs;            // 0x08
};

inline void FreeMemory_1407E7240(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Holder_1407E7240
{
    const void* pVtbl;              // 0x00
    void* _unk08;                   // 0x08
    Counted_1407E7240* pShared;     // 0x10
    void* pBuffer;                  // 0x18
};

// 0x00000001407E7240
void sub_00000001407E7240(Holder_1407E7240* pThis)
{
    pThis->pVtbl = g_00000001417557C8;
    if (pThis->pBuffer)
    {
        FreeMemory_1407E7240(pThis->pBuffer);
        pThis->pBuffer = 0;
    }
    Counted_1407E7240* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->~Counted_1407E7240();
        FreeMemory_1407E7240(pShared);
    }
}
