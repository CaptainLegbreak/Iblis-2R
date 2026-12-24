struct Sink_1412EAF40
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
    virtual void Send(void* pFirst, void* pSecond, unsigned long long nTypeAndSize, void* pPayload);
};

struct Host_1412EAF40
{
    char pad00[0x210];
    Sink_1412EAF40 tSink;      // 0x210
};

struct Request_1412EAF40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Finish();
    Host_1412EAF40* pHost;     // 0x08
    void* pFirst;       // 0x10
    void* pSecond;      // 0x18
};

// Sends the payload through the host's sink, then finishes the request.
// 0x00000001412EAF40
void sub_00000001412EAF40(Request_1412EAF40* pRequest, void** ppPayload)
{
    pRequest->pHost->tSink.Send(pRequest->pFirst, pRequest->pSecond, 0x60000000Dull, *ppPayload);
    pRequest->Finish();
}
