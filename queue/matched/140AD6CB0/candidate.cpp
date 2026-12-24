typedef void (*Callback_0000000140AD6CB0)(void* pContext, void* pOwner, void* pUser);

struct Request_0000000140AD6CB0
{
    char unk0x00[0x10];
    char* pOwner;                           // 0x10
    void* pUser;                            // 0x18
    Callback_0000000140AD6CB0 pfnDone;      // 0x20
    void* pContext;                         // 0x28
    unsigned char nState;                   // 0x30
    unsigned char nSubState;                // 0x31
    unsigned char bReady;                   // 0x32
    char unk0x33[0x48 - 0x33];
    unsigned char nStage;                   // 0x48
    char unk0x49[0x50 - 0x49];
    char tData[0xC0 - 0x50];                // 0x50
    int nHandle;                            // 0xC0
};

void sub_0000000140ABBC80(void* pSet, void* pData);   // 0x0000000140ABBC80
struct Owner_140ACD8F0;
void sub_0000000140ACD8F0(Owner_140ACD8F0* pThis, unsigned int nKey);   // 0x0000000140ACD8F0

// Finishes the request when it is ready (state 2, callback); otherwise queues its data on the owner.
// 0x0000000140AD6CB0
void sub_0000000140AD6CB0(Request_0000000140AD6CB0* pRequest)
{
    if (pRequest->bReady)
    {
        pRequest->nStage = 3;
        if (pRequest->nHandle)
        {
            sub_0000000140ACD8F0((Owner_140ACD8F0*)(pRequest->pOwner + 0x460), pRequest->nHandle);
            pRequest->nHandle = 0;
        }
        pRequest->nState = 2;
        pRequest->nSubState = 0;
        if (pRequest->pfnDone)
            pRequest->pfnDone(pRequest->pContext, pRequest->pOwner, pRequest->pUser);
        return;
    }
    sub_0000000140ABBC80(pRequest->pOwner + 0x450, pRequest->tData);
}
