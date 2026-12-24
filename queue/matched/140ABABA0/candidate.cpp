struct CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Owner_140AB8630
{
    void sub_0000000140AB8630(char* pMemory);   // 0x0000000140AB8630
};
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct Context_140ABABA0
{
    unsigned char aUnknown00[0x890];
    unsigned char aHeap[1];                 // 0x890
};

struct Link_140ABABA0
{
    Link_140ABABA0* pNext;                  // 0x00
    Link_140ABABA0* pPrev;                  // 0x08

    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
};

// A pending request: its completion callback, the data it holds and its place in the owner's list.
struct Request_140ABABA0
{
    unsigned char aUnknown00[0x48];
    void* pInline;                          // 0x48
    unsigned char aUnknown50[0x08];
    void (*pfnDone)(void* pContext, bool bFlag);   // 0x58
    void* pDoneContext;                     // 0x60
    unsigned char aUnknown68[0x10];
    void* pData;                            // 0x78
    Link_140ABABA0 tLink;                   // 0x80
};

struct LockGuard_140ABABA0
{
    CRITICAL_SECTION* pSection;

    explicit LockGuard_140ABABA0(CRITICAL_SECTION* pIn) : pSection(pIn) { EnterCriticalSection(pSection); }
    ~LockGuard_140ABABA0() { LeaveCriticalSection(pSection); }
};

struct Owner_140ABABA0
{
    Context_140ABABA0* pContext;            // 0x00
    unsigned char aUnknown08[0x40];
    unsigned char aFreeList[0x98];          // 0x48
    CRITICAL_SECTION tLock;                 // 0xE0
    unsigned char aUnknown108[4];
    long volatile nPending;                 // 0x10C
};
void sub_0000000140ABA8F0(Owner_140ABABA0* pOwner);   // 0x0000000140ABA8F0

// Finishes a request: runs its callback, frees heap data, drops the pending count and, under the lock, takes
// it off the active list, returns it to the free list and lets the owner move on.
// 0x0000000140ABABA0
void sub_0000000140ABABA0(Owner_140ABABA0* pOwner, Request_140ABABA0* pRequest, bool bFlag)
{
    if (pRequest->pfnDone)
        pRequest->pfnDone(pRequest->pDoneContext, bFlag);
    void* pData = pRequest->pData;
    if (pData && pData != pRequest->pInline)
    {
        ((Owner_140AB8630*)(pOwner->pContext->aHeap))->sub_0000000140AB8630((char*)pData);
        pRequest->pData = nullptr;
    }
    _InterlockedExchangeAdd(&pOwner->nPending, -1);
    LockGuard_140ABABA0 tGuard(&pOwner->tLock);
    pRequest->tLink.Unlink();
    sub_0000000140B4DDE0(pOwner->aFreeList, reinterpret_cast<char*>(pRequest));
    sub_0000000140ABA8F0(pOwner);
}
