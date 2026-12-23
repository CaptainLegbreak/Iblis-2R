// Finishes a request from its status: on a zero status marks the result done and successful and passes the payload
// to the context's handler; otherwise marks it done and failed with the status packed as one 64-bit code and reports
// that code (with an empty message). Either way hands the result to the context's sink, clears its busy flag and
// tells its listener.

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Status_1413B0BB0
{
    unsigned int nMajor;                    // 0x00
    unsigned int nMinor;                    // 0x04

    unsigned long long Code() const { return (unsigned long long)nMajor << 32 | nMinor; }
};

struct Result_1413B0BB0
{
    char _unk0x00[0x30];
    unsigned int nFlags;                    // 0x30
    char _unk0x34[0x28];
    bool bSucceeded;                        // 0x5C
    char _unk0x5D[3];
    unsigned long long nCode;               // 0x60

    void SetDone(bool bOk)
    {
        nFlags |= 0x20;
        bSucceeded = bOk;
    }
    void SetError(const Status_1413B0BB0& tStatus)
    {
        unsigned long long nValue = tStatus.Code();
        nFlags |= 0x40;
        nCode = nValue;
    }
};

struct Info_1413B0BB0
{
    char _unk0x00[0x38];
    void** ppPayload;                       // 0x38
};

struct Handler_1413B0BB0
{
    virtual void Slot0();
    virtual void OnSuccess(void* pArg, void* pPayload);
    virtual void OnError(void* pArg, unsigned long long nCode, const char* pMessage);
};

struct Sink_1413B0BB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Take(Result_1413B0BB0* pResult);
};

struct Listener_1413B0BB0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Changed();
};

struct Context_1413B0BB0
{
    char _unk0x00[0x20];
    Listener_1413B0BB0* pListener;          // 0x20
    char _unk0x28[0x10];
    Sink_1413B0BB0* pSink;                  // 0x38
    Handler_1413B0BB0* tHandler[1];         // 0x40 (an embedded handler object; its vtable pointer sits here)
    char _unk0x48[0x28];
    bool bBusy;                             // 0x70
};

struct Request_1413B0BB0
{
    char _unk0x00[8];
    Result_1413B0BB0* pResult;              // 0x08
    char _unk0x10[8];
    Context_1413B0BB0* pContext;            // 0x18
    void* pArg;                             // 0x20

    void Finish(const Status_1413B0BB0* pStatus, const Info_1413B0BB0* pInfo);
};

// 0x00000001413B0BB0
void Request_1413B0BB0::Finish(const Status_1413B0BB0* pStatus, const Info_1413B0BB0* pInfo)
{
    if (pStatus->nMajor == 0 && pStatus->nMinor == 0)
    {
        pResult->SetDone(true);
        ((Handler_1413B0BB0*)pContext->tHandler)->OnSuccess(pArg, *pInfo->ppPayload);
    }
    else
    {
        pResult->SetDone(false);
        pResult->SetError(*pStatus);
        ((Handler_1413B0BB0*)pContext->tHandler)->OnError(pArg, pStatus->Code(), g_00000001415F6C40);
    }
    pContext->pSink->Take(pResult);
    pContext->bBusy = false;
    pContext->pListener->Changed();
}
