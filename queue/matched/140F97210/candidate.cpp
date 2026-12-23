extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130

struct Counted_140F97210
{
    virtual ~Counted_140F97210();
    long volatile nRefs;            // 0x08
};

inline void FreeMemory_140F97210(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Holder_140F97210
{
    Counted_140F97210* pShared;     // 0x00
    void* pData;                    // 0x08
    int nSize;                      // 0x10
};

// Clears and frees the buffer, then drops the reference to the shared object, destroying and freeing it with the last.
// 0x0000000140F97210
void sub_0000000140F97210(Holder_140F97210* pThis)
{
    if (pThis->pData)
    {
        sub_00000001407E6130((Counted_1407E6130**)pThis->pData, 0, pThis->nSize);
        if (pThis->pData)
        {
            FreeMemory_140F97210(pThis->pData);
            pThis->pData = nullptr;
        }
    }
    Counted_140F97210* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->~Counted_140F97210();
        FreeMemory_140F97210(pShared);
    }
}
