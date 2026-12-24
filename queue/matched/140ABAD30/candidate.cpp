// Finishes a request: runs its completion step (0x140ABADE0) and tells its callback the result, then under the
// owner's lock drops its pending item (unless it is the request's own), unlinks it from its list and gives it
// back to the owner's pool (0x140B4DDE0).
struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct Link_140ABAD30
{
    void Unlink()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = this;
        pNext = this;
    }
    Link_140ABAD30* pNext;                  // 0x00
    Link_140ABAD30* pPrev;                  // 0x08
};

struct Guard_140ABAD30
{
    CRITICAL_SECTION* pLock;
    explicit Guard_140ABAD30(CRITICAL_SECTION* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~Guard_140ABAD30() { LeaveCriticalSection(pLock); }
};
struct Context_140ABAD30
{
    unsigned char pad000[0x890];
    unsigned char aPending[1];              // 0x890
};
struct Owner_140ABAD30
{
    Context_140ABAD30* pContext;            // 0x00
    unsigned char pad08[0x48 - 0x08];
    unsigned char aPool[0xE0 - 0x48];       // 0x48
    CRITICAL_SECTION* GetLock() { return (CRITICAL_SECTION*)((char*)this + 0xE0); }
};
struct Request_140ABAD30
{
    Owner_140ABAD30* pOwner;                // 0x00
    unsigned char pad08[0x48 - 0x08];
    void* pOwnItem;                         // 0x48
    unsigned char pad50[0x58 - 0x50];
    void (*pfnDone)(void* pContext, bool bOk);   // 0x58
    void* pDoneContext;                     // 0x60
    unsigned char pad68[0x78 - 0x68];
    void* pItem;                            // 0x78
    Link_140ABAD30 tLink;                   // 0x80
};

bool sub_0000000140ABADE0(Request_140ABAD30* pRequest);   // 0x0000000140ABADE0
struct Owner_140AB8630
{
    void sub_0000000140AB8630(char* pMemory);   // 0x0000000140AB8630
};
void sub_0000000140B4DDE0(void* pPool, char* pObject);   // 0x0000000140B4DDE0

// 0x0000000140ABAD30
void sub_0000000140ABAD30(Request_140ABAD30* pRequest)
{
    bool bOk = sub_0000000140ABADE0(pRequest);
    Owner_140ABAD30* pOwner = pRequest->pOwner;
    if (pRequest->pfnDone)
        pRequest->pfnDone(pRequest->pDoneContext, bOk);
    Guard_140ABAD30 tGuard(pOwner->GetLock());
    if (pRequest->pItem && pRequest->pItem != pRequest->pOwnItem)
    {
        ((Owner_140AB8630*)(pOwner->pContext->aPending))->sub_0000000140AB8630((char*)pRequest->pItem);
        pRequest->pItem = nullptr;
    }
    pRequest->tLink.Unlink();
    sub_0000000140B4DDE0(pOwner->aPool, (char*)pRequest);
}
