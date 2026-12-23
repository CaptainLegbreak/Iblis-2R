typedef void (*Callback_0000000140B50C90)(void* pContext, void* pOwner, void* pUser);

struct Request_0000000140B50C90
{
    char unk0x00[0x10];
    char* pOwner;                           // 0x10
    void* pUser;                            // 0x18
    Callback_0000000140B50C90 pfnDone;      // 0x20
    void* pContext;                         // 0x28
    unsigned char nState;                   // 0x30
    unsigned char nSubState;                // 0x31
    char unk0x32[0x48 - 0x32];
    unsigned char nStage;                   // 0x48
    char unk0x49[0x50 - 0x49];
    char tData[0xC0 - 0x50];                // 0x50
    int nHandle;                            // 0xC0
};

bool sub_0000000140B35D70(void* pSet, void* pData);   // 0x0000000140B35D70
// iblis: differs this caller tests al after the call, so the helper returns a bool here
struct Owner_140B47850;
void sub_0000000140B47850(Owner_140B47850* pThis, unsigned int nKey);   // 0x0000000140B47850

// Finishes the request once its data is accepted: frees its handle, marks it done and runs the completion callback.
// 0x0000000140B50C90
void sub_0000000140B50C90(Request_0000000140B50C90* pRequest)
{
    if (pRequest->nStage == 3)
        return;
    if (!sub_0000000140B35D70(pRequest->pOwner + 0x450, pRequest->tData))
        return;
    pRequest->nStage = 3;
    if (pRequest->nHandle)
    {
        sub_0000000140B47850((Owner_140B47850*)(pRequest->pOwner + 0x460), pRequest->nHandle);
        pRequest->nHandle = 0;
    }
    pRequest->nState = 2;
    pRequest->nSubState = 0;
    if (pRequest->pfnDone)
        pRequest->pfnDone(pRequest->pContext, pRequest->pOwner, pRequest->pUser);
}
