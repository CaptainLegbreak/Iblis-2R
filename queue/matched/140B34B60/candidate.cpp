struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Owner_140B325F0
{
    void sub_0000000140B325F0(char* pMemory);   // 0x0000000140B325F0
};
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180

struct Context_140B34B60
{
    unsigned char aUnknown00[0x890];
    unsigned char aHeap[1];                 // 0x890
};

struct Link_140B34B60
{
    Link_140B34B60* pNext;                  // 0x00
    Link_140B34B60* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

// A pending request: its completion callback, the data it holds and its place in the owner's list.
struct Request_140B34B60
{
    unsigned char aUnknown00[0x48];
    void* pInline;                          // 0x48
    unsigned char aUnknown50[0x08];
    void (*pfnDone)(void* pContext, bool bFlag);   // 0x58
    void* pDoneContext;                     // 0x60
    unsigned char aUnknown68[0x10];
    void* pData;                            // 0x78
    Link_140B34B60 tLink;                   // 0x80
};

struct LockGuard_140B34B60
{
    CRITICAL_SECTION* pSection;

    explicit LockGuard_140B34B60(CRITICAL_SECTION* pIn) : pSection(pIn) { EnterCriticalSection(pSection); }
    ~LockGuard_140B34B60() { LeaveCriticalSection(pSection); }
};

struct Owner_140B34B60
{
    Context_140B34B60* pContext;            // 0x00
    unsigned char aUnknown08[0x40];
    unsigned char aFreeList[0x98];          // 0x48
    CRITICAL_SECTION tLock;                 // 0xE0
    unsigned char aUnknown108[4];
    long volatile nPending;                 // 0x10C
};
void sub_0000000140B348B0(Owner_140B34B60* pOwner);   // 0x0000000140B348B0

// Finishes a request: runs its callback, frees heap data, drops the pending count and, under the lock, takes
// it off the active list, returns it to the free list and lets the owner move on.
// 0x0000000140B34B60
void sub_0000000140B34B60(Owner_140B34B60* pOwner, Request_140B34B60* pRequest, bool bFlag)
{
    if (pRequest->pfnDone)
        pRequest->pfnDone(pRequest->pDoneContext, bFlag);
    void* pData = pRequest->pData;
    if (pData && pData != pRequest->pInline)
    {
        ((Owner_140B325F0*)(pOwner->pContext->aHeap))->sub_0000000140B325F0((char*)pData);
        pRequest->pData = nullptr;
    }
    _InterlockedExchangeAdd(&pOwner->nPending, -1);
    LockGuard_140B34B60 tGuard(&pOwner->tLock);
    pRequest->tLink.Unlink();
    sub_0000000140BC8180(pOwner->aFreeList, reinterpret_cast<char*>(pRequest));
    sub_0000000140B348B0(pOwner);
}
