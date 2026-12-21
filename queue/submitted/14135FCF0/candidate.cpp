extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Object_14135A490;
bool sub_000000014135A490(void* pObject);   // 0x000000014135A490


struct ILock_14135FCF0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct ISink_14135FCF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnDone(void* pResult);     // 0x18
    virtual void OnError(void* pRequest, unsigned long long nError, const char* szMessage);   // nError: code in the low half, category in the high half   // 0x20
};

struct Guard_14135FCF0
{
    ILock_14135FCF0* pLock;
    Guard_14135FCF0(ILock_14135FCF0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_14135FCF0() { pLock->Unlock(); }
};

struct Request_14135FCF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Finish();                  // 0x38

    char pad08[0x18];
    Object_14135A490* pOwner;               // 0x20
    char pad28[0x10];
    void* pPending;                         // 0x38
    char pad40[0x58];
    ILock_14135FCF0* pLock;                 // 0x98
    ISink_14135FCF0 tSink;                  // 0xA0
    char padA8[0x30];
    bool bReady;                            // 0xD8
    bool bDone;                             // 0xD9

    void Complete(void* pRequest, void* pResult);
};

// Under the lock: when not ready, reports error 12 (category 5) to the sink; otherwise clears the pending
// pointer, marks the request done, hands the result to the sink and finishes when the owner allows it.
// 0x000000014135FCF0
void Request_14135FCF0::Complete(void* pRequest, void* pResult)
{
    Guard_14135FCF0 tGuard(pLock);
    if (!bReady)
    {
        tSink.OnError(pRequest, 0x50000000Cull, g_00000001415F6C40);
        return;
    }
    pPending = nullptr;
    bDone = true;
    tSink.OnDone(pResult);
    if (sub_000000014135A490(pOwner))
        Finish();
}
