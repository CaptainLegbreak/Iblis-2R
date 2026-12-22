// Starts the check of a request, or finishes it at once when there is nothing to do: with the result given, without one
// when its item is its own and says so, by doing it here for a request of kind 3, and otherwise by a job that calls
// 0x140B34CF0.
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Request_140B34C20;
struct IJobQueue_140B34C20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfnJob)(Request_140B34C20*), Request_140B34C20* pRequest);
};
struct Context_140B34C20
{
    char pad000[0xA00];
    IJobQueue_140B34C20* pQueue;            // 0xA00
};
struct Owner_140B34C20
{
    Context_140B34C20* pContext;            // 0x00
    char pad08[0xE0 - 0x08];
    char aLock[0x10C - 0xE0];               // 0xE0
    long volatile nPending;                 // 0x10C

    CRITICAL_SECTION* GetLock() { return (CRITICAL_SECTION*)aLock; }
};
struct Request_140B34C20
{
    Owner_140B34C20* pOwner;                // 0x00
    char pad08[0x48 - 0x08];
    void* pOwnItem;                         // 0x48
    char pad50;
    unsigned char nKind;                    // 0x51
    char pad52[2];
    unsigned char nFlags;                   // 0x54
    char pad55[0x78 - 0x55];
    void* pItem;                            // 0x78
};
struct Guard_140B34C20
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140B34C20(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140B34C20() { LeaveCriticalSection(pLock); }
};

struct Owner_140B34B60;
struct Request_140B34B60;
void sub_0000000140B34B60(Owner_140B34B60* pOwner, Request_140B34B60* pRequest, bool bFlag);   // 0x0000000140B34B60
struct Request_140B34CF0;
bool sub_0000000140B34DA0(Request_140B34CF0* pRequest);   // 0x0000000140B34DA0
void sub_0000000140B34CF0(Request_140B34CF0* pRequest);   // 0x0000000140B34CF0
void sub_0000000140B348B0(Owner_140B34B60* pOwner);   // 0x0000000140B348B0

// 0x0000000140B34C20
void sub_0000000140B34C20(Request_140B34C20* pRequest, bool bDone)
{
    Owner_140B34C20* pOwner = pRequest->pOwner;
    if (bDone)
    {
        sub_0000000140B34B60((Owner_140B34B60*)pOwner, (Request_140B34B60*)pRequest, bDone);
        return;
    }
    if (pRequest->pItem == pRequest->pOwnItem && (pRequest->nFlags & 2))
    {
        sub_0000000140B34B60((Owner_140B34B60*)pOwner, (Request_140B34B60*)pRequest, false);
        return;
    }
    if (pRequest->nKind == 3)
    {
        sub_0000000140B34B60((Owner_140B34B60*)pOwner, (Request_140B34B60*)pRequest, sub_0000000140B34DA0((Request_140B34CF0*)pRequest));
        return;
    }
    pOwner->pContext->pQueue->Post((void (*)(Request_140B34C20*))sub_0000000140B34CF0, pRequest);
    _InterlockedExchangeAdd(&pOwner->nPending, -1);
    Guard_140B34C20 tGuard(pOwner->GetLock());
    sub_0000000140B348B0((Owner_140B34B60*)pOwner);
}
