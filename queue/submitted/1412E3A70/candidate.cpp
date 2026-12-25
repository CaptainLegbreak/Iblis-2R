struct Handler_1412E3A70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void OnDone(void* pRequest);
    virtual void OnFailed(void* pRequest, unsigned long long nError, const char* szText);
};
struct Client_1412E3A70
{
    char pad000[0x30];
    Handler_1412E3A70 tHandler;                  // 0x30
};
struct Status_1412E3A70
{
    unsigned int nService;                  // 0x00
    unsigned int nCode;                     // 0x04
};
struct Callback_1412E3A70
{
    void* pVtbl;                            // 0x00
    Client_1412E3A70* pClient;                   // 0x08
    void* pRequest;                         // 0x10
};

// Tells the client that its request is done, or which error ended it.
// 0x00000001412E3A70
void sub_00000001412E3A70(Callback_1412E3A70* pThis, const Status_1412E3A70* pStatus)
{
    if (pStatus->nService == 0 && pStatus->nCode == 0)
    {
        Handler_1412E3A70* pHandler = &pThis->pClient->tHandler;
        pHandler->OnDone(pThis->pRequest);
    }
    else
    {
        Handler_1412E3A70* pHandler = &pThis->pClient->tHandler;
        pHandler->OnFailed(pThis->pRequest, (static_cast<unsigned long long>(pStatus->nService) << 32) | pStatus->nCode, "[INTERNAL] Rpc Failed");
    }
}
