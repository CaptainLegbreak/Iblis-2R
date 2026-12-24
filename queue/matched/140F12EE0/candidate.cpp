extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010

struct Counted_140F12EE0
{
    virtual ~Counted_140F12EE0();
    long volatile nRefs;            // 0x08
};

inline void FreeMemory_140F12EE0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Holder_140F12EE0
{
    Counted_140F12EE0* pShared;     // 0x00
    void* pData;                    // 0x08
    int nSize;                      // 0x10
};

// Clears and frees the buffer, then drops the reference to the shared object, destroying and freeing it with the last.
// 0x0000000140F12EE0
void sub_0000000140F12EE0(Holder_140F12EE0* pThis)
{
    if (pThis->pData)
    {
        sub_0000000140775010((Counted_140775010**)pThis->pData, 0, pThis->nSize);
        if (pThis->pData)
        {
            FreeMemory_140F12EE0(pThis->pData);
            pThis->pData = nullptr;
        }
    }
    Counted_140F12EE0* pShared = pThis->pShared;
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->~Counted_140F12EE0();
        FreeMemory_140F12EE0(pShared);
    }
}
