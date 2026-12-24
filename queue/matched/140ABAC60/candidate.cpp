// Starts the check of a request, or finishes it at once when there is nothing to do: with the result given, without one
// when its item is its own and says so, by doing it here for a request of kind 3, and otherwise by a job that calls
// 0x140ABAD30.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Request_140ABAC60;
struct IJobQueue_140ABAC60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfnJob)(Request_140ABAC60*), Request_140ABAC60* pRequest);
};
struct Context_140ABAC60
{
    char pad000[0xA00];
    IJobQueue_140ABAC60* pQueue;            // 0xA00
};
struct Owner_140ABAC60
{
    Context_140ABAC60* pContext;            // 0x00
    char pad08[0xE0 - 0x08];
    char aLock[0x10C - 0xE0];               // 0xE0
    long volatile nPending;                 // 0x10C

    CRITICAL_SECTION* GetLock() { return (CRITICAL_SECTION*)aLock; }
};
struct Request_140ABAC60
{
    Owner_140ABAC60* pOwner;                // 0x00
    char pad08[0x48 - 0x08];
    void* pOwnItem;                         // 0x48
    char pad50;
    unsigned char nKind;                    // 0x51
    char pad52[2];
    unsigned char nFlags;                   // 0x54
    char pad55[0x78 - 0x55];
    void* pItem;                            // 0x78
};
struct Guard_140ABAC60
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140ABAC60(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140ABAC60() { LeaveCriticalSection(pLock); }
};

struct Owner_140ABABA0;
struct Request_140ABABA0;
void sub_0000000140ABABA0(Owner_140ABABA0* pOwner, Request_140ABABA0* pRequest, bool bFlag);   // 0x0000000140ABABA0
struct Request_140ABAD30;
bool sub_0000000140ABADE0(Request_140ABAD30* pRequest);   // 0x0000000140ABADE0
void sub_0000000140ABAD30(Request_140ABAD30* pRequest);   // 0x0000000140ABAD30
void sub_0000000140ABA8F0(Owner_140ABABA0* pOwner);   // 0x0000000140ABA8F0

// 0x0000000140ABAC60
void sub_0000000140ABAC60(Request_140ABAC60* pRequest, bool bDone)
{
    Owner_140ABAC60* pOwner = pRequest->pOwner;
    if (bDone)
    {
        sub_0000000140ABABA0((Owner_140ABABA0*)pOwner, (Request_140ABABA0*)pRequest, bDone);
        return;
    }
    if (pRequest->pItem == pRequest->pOwnItem && (pRequest->nFlags & 2))
    {
        sub_0000000140ABABA0((Owner_140ABABA0*)pOwner, (Request_140ABABA0*)pRequest, false);
        return;
    }
    if (pRequest->nKind == 3)
    {
        sub_0000000140ABABA0((Owner_140ABABA0*)pOwner, (Request_140ABABA0*)pRequest, sub_0000000140ABADE0((Request_140ABAD30*)pRequest));
        return;
    }
    pOwner->pContext->pQueue->Post((void (*)(Request_140ABAC60*))sub_0000000140ABAD30, pRequest);
    _InterlockedExchangeAdd(&pOwner->nPending, -1);
    Guard_140ABAC60 tGuard(pOwner->GetLock());
    sub_0000000140ABA8F0((Owner_140ABABA0*)pOwner);
}
