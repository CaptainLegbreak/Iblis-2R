
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* pCriticalSection);

extern char g_000000014169E950[];   // 0x000000014169E950

struct Node_140B911F0;

struct Head_140B911F0
{
    Node_140B911F0* pTop;   // 0x00
    long long nTag;         // 0x08
};

struct CriticalSection_140B911F0
{
    char aData[0x28];
};

struct Pool_140B911F0
{
    void* const* pVtbl;                     // 0x00
    void* pUnknown08;                       // 0x08
    Head_140B911F0 tFree;                   // 0x10
    Head_140B911F0 tUsed;                   // 0x20
    CriticalSection_140B911F0 tLock;        // 0x30
    unsigned long long nBlockCount;         // 0x58
    unsigned long long nBlockSize;          // 0x60
    unsigned long long nAlignment;          // 0x68
    int nAllocated;                         // 0x70
};

inline void Store_140B911F0(Head_140B911F0* pHead, Node_140B911F0* pTop, long long nTag)
{
    Head_140B911F0 tOld = *pHead;
    while (!_InterlockedCompareExchange128((long long volatile*)pHead, nTag, (long long)pTop, (long long*)&tOld.pTop))
    {
    }
}

// 0x0000000140B911F0
Pool_140B911F0* sub_0000000140B911F0(Pool_140B911F0* pThis, void* pUnused, unsigned long long nBlockSize)
{
    pThis->pVtbl = (void* const*)g_000000014169E950;
    Store_140B911F0(&pThis->tFree, nullptr, 0);
    Store_140B911F0(&pThis->tUsed, nullptr, 0);
    pThis->nAllocated = 0;
    pThis->nBlockCount = 0x80;
    pThis->nAlignment = 0x10;
    pThis->nBlockSize = nBlockSize < 8 ? 8 : nBlockSize;
    InitializeCriticalSection(&pThis->tLock);
    return pThis;
}
