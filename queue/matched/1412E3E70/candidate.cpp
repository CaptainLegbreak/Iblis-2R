struct Handler_1412E3E70
{
    virtual void Slot0();
    virtual void OnDone(void* pRequest, void* pResult);
    virtual void OnFailed(void* pRequest, unsigned long long nError, const char* szText);
};
struct Client_1412E3E70
{
    char pad000[0x30];
    Handler_1412E3E70 tHandler;                  // 0x30
};
struct Status_1412E3E70
{
    unsigned int nService;                  // 0x00
    unsigned int nCode;                     // 0x04
};
struct Response_1412E3E70
{
    char unk0x00[0x38];
    void* pResult;                          // 0x38
};
struct Callback_1412E3E70
{
    void* pVtbl;                            // 0x00
    Client_1412E3E70* pClient;                   // 0x08
    void* pRequest;                         // 0x10
};

// Tells the client that its request is done, or which error ended it.
// 0x00000001412E3E70
void sub_00000001412E3E70(Callback_1412E3E70* pThis, const Status_1412E3E70* pStatus, const Response_1412E3E70* pResponse)
{
    if (pStatus->nService == 0 && pStatus->nCode == 0)
    {
        Handler_1412E3E70* pHandler = &pThis->pClient->tHandler;
        pHandler->OnDone(pThis->pRequest, pResponse->pResult);
    }
    else
    {
        Handler_1412E3E70* pHandler = &pThis->pClient->tHandler;
        pHandler->OnFailed(pThis->pRequest, (static_cast<unsigned long long>(pStatus->nService) << 32) | pStatus->nCode, "[INTERNAL] Rpc Failed");
    }
}
