// Finishes a request: runs its completion step (0x140B34DA0) and tells its callback the result, then under the
// owner's lock drops its pending item (unless it is the request's own), unlinks it from its list and gives it
// back to the owner's pool (0x140BC8180).
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Link_140B34CF0
{
    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
    Link_140B34CF0* pNext;                  // 0x00
    Link_140B34CF0* pPrev;                  // 0x08
};

struct Guard_140B34CF0
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140B34CF0(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140B34CF0() { LeaveCriticalSection(pLock); }
};
struct Context_140B34CF0
{
    unsigned char pad000[0x890];
    unsigned char aPending[1];              // 0x890
};
struct Owner_140B34CF0
{
    Context_140B34CF0* pContext;            // 0x00
    unsigned char pad08[0x48 - 0x08];
    unsigned char aPool[0xE0 - 0x48];       // 0x48
    CRITICAL_SECTION* GetLock() { return (CRITICAL_SECTION*)((char*)this + 0xE0); }
};
struct Request_140B34CF0
{
    Owner_140B34CF0* pOwner;                // 0x00
    unsigned char pad08[0x48 - 0x08];
    void* pOwnItem;                         // 0x48
    unsigned char pad50[0x58 - 0x50];
    void (*pfnDone)(void* pContext, bool bOk);   // 0x58
    void* pDoneContext;                     // 0x60
    unsigned char pad68[0x78 - 0x68];
    void* pItem;                            // 0x78
    Link_140B34CF0 tLink;                   // 0x80
};

bool sub_0000000140B34DA0(Request_140B34CF0* pRequest);   // 0x0000000140B34DA0
struct Owner_140B325F0
{
    void sub_0000000140B325F0(char* pMemory);   // 0x0000000140B325F0
};
void sub_0000000140BC8180(void* pPool, char* pObject);   // 0x0000000140BC8180

// 0x0000000140B34CF0
void sub_0000000140B34CF0(Request_140B34CF0* pRequest)
{
    bool bOk = sub_0000000140B34DA0(pRequest);
    Owner_140B34CF0* pOwner = pRequest->pOwner;
    if (pRequest->pfnDone)
        pRequest->pfnDone(pRequest->pDoneContext, bOk);
    Guard_140B34CF0 tGuard(pOwner->GetLock());
    if (pRequest->pItem && pRequest->pItem != pRequest->pOwnItem)
    {
        ((Owner_140B325F0*)(pOwner->pContext->aPending))->sub_0000000140B325F0((char*)pRequest->pItem);
        pRequest->pItem = nullptr;
    }
    pRequest->tLink.Unlink();
    sub_0000000140BC8180(pOwner->aPool, (char*)pRequest);
}
