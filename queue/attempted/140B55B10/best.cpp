// 0x0000000140B55B10  hands a finished request to the store; on success records it, updates the pending count
// and, once nothing is left, reports the result through the owner's callback.

struct Request_140B55B10
{
    char pad0x00[0x08];
    int nKind;                      // 0x08
    int nFlags;                     // 0x0C
    char pad0x10[0x08];
    void* pKey;                     // 0x18
};

typedef void (*DoneFn_140B55B10)(Request_140B55B10* pRequest);

struct Store_140B55B10
{
    virtual void v00() = 0; virtual void v08() = 0; virtual void v10() = 0; virtual void v18() = 0;
    virtual void v20() = 0; virtual void v28() = 0; virtual void v30() = 0; virtual void v38() = 0;
    virtual void v40() = 0; virtual void v48() = 0; virtual void v50() = 0; virtual void v58() = 0;
    virtual bool Submit(void* pSlot, void* pKey, int nKind, int nFlags, DoneFn_140B55B10 pfnDone, Request_140B55B10* pRequest) = 0; // 0x60
};

struct Owner_140B55B10
{
    char pad0x000[0x890];
    char table[0x168];              // 0x890
    Store_140B55B10* pStore;        // 0x9F8
};

typedef void (*ResultFn_140B55B10)(void* pContext, bool bOk, void* pUser, int nUser);

struct Loader_140B55B10
{
    char pad0x000[0x20];
    void* pUser;                    // 0x20
    int nUser;                      // 0x28
    char pad0x02C[0x04];
    char list[0xC0];                // 0x30
    Owner_140B55B10* pOwner;        // 0xF0
    char slot[0x60];                // 0xF8
    ResultFn_140B55B10 pfnResult;   // 0x158
    void* pResultContext;           // 0x160
    char pad0x168[0x0C];
    bool bOk;                       // 0x174
    char pad0x175[0x03];
    int nPending;                   // 0x178
};

void sub_000000014642A33F(Request_140B55B10* pRequest);   // 0x000000014642A33F
void sub_0000000140B325F0(void* pTable, void* pKey);   // 0x0000000140B325F0
void sub_0000000140BC8180(void* pList, Request_140B55B10* pRequest);   // 0x0000000140BC8180
bool sub_0000000140B55D70(Loader_140B55B10* pLoader);   // 0x0000000140B55D70

// 0x0000000140B55B10
void sub_0000000140B55B10(Loader_140B55B10* pLoader, Request_140B55B10* pRequest)
{
    bool bOk = pLoader->pOwner->pStore->Submit(pLoader->slot, pRequest->pKey, pRequest->nKind, pRequest->nFlags,
        sub_000000014642A33F, pRequest);
    if (bOk)
    {
        sub_0000000140B325F0(pLoader->pOwner->table, pRequest->pKey);
        --pLoader->nPending;
        sub_0000000140BC8180(pLoader->list, pRequest);
        pLoader->bOk = bOk;
        if (sub_0000000140B55D70(pLoader))
        {
            ResultFn_140B55B10 pfnResult = pLoader->pfnResult;
            if (pfnResult != nullptr)
                pfnResult(pLoader->pResultContext, pLoader->bOk, pLoader->pUser, pLoader->nUser);
        }
    }
}
