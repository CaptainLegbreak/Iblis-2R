extern "C" unsigned char _InterlockedCompareExchange128(long long volatile* pDestination, long long nExchangeHigh,
                                                        long long nExchangeLow, long long* pComparandResult);
#pragma intrinsic(_InterlockedCompareExchange128)

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);

extern const char g_000000014178BED0[];   // 0x000000014178BED0

struct Node_140C0BEC0;

struct Head_140C0BEC0
{
    Node_140C0BEC0* pTop;   // 0x00
    long long nTag;         // 0x08
};

struct CriticalSection_140C0BEC0
{
    char aData[0x28];
};

struct Pool_140C0BEC0
{
    void* const* pVtbl;                     // 0x00
    void* pUnknown08;                       // 0x08
    Head_140C0BEC0 tFree;                   // 0x10
    Head_140C0BEC0 tUsed;                   // 0x20
    CriticalSection_140C0BEC0 tLock;        // 0x30
    unsigned long long nBlockCount;         // 0x58
    unsigned long long nBlockSize;          // 0x60
    unsigned long long nAlignment;          // 0x68
    int nAllocated;                         // 0x70
};

inline void Store_140C0BEC0(Head_140C0BEC0* pHead, Node_140C0BEC0* pTop, long long nTag)
{
    Head_140C0BEC0 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, nTag, (long long)pTop, (long long*)&tOld.pTop))
    {
    }
}

// 0x0000000140C0BEC0
Pool_140C0BEC0* sub_0000000140C0BEC0(Pool_140C0BEC0* pThis, void* pUnused, unsigned long long nBlockSize)
{
    pThis->pVtbl = (void* const*)g_000000014178BED0;
    Store_140C0BEC0(&pThis->tFree, nullptr, 0);
    Store_140C0BEC0(&pThis->tUsed, nullptr, 0);
    pThis->nAllocated = 0;
    pThis->nBlockCount = 0x80;
    pThis->nAlignment = 0x10;
    pThis->nBlockSize = nBlockSize < 8 ? 8 : nBlockSize;
    InitializeCriticalSection(&pThis->tLock);
    return pThis;
}
