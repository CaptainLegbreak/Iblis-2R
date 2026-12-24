unsigned long long sub_000000014005F000(const char* pText, unsigned long long nLength, const char* pFind, unsigned long long nStart, unsigned long long nFindLength);   // 0x000000014005F000

struct Object_1412D4F40
{
    char unk0x00[0x20];
    const char* pText;                      // 0x20
    unsigned long long nLength;             // 0x28
};

struct ILock_1412D4F40
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct ISink_1412D4F40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void OnDone(void* pResult);     // 0x18
    virtual void OnError(void* pRequest, unsigned long long nError, const char* szMessage);   // nError: code in the low half, category in the high half   // 0x20
};

struct Guard_1412D4F40
{
    ILock_1412D4F40* pLock;
    Guard_1412D4F40(ILock_1412D4F40* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_1412D4F40() { pLock->Unlock(); }
};

struct Request_1412D4F40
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
    Object_1412D4F40* pOwner;               // 0x20
    char pad28[0x10];
    void* pPending;                         // 0x38
    char pad40[0x58];
    ILock_1412D4F40* pLock;                 // 0x98
    ISink_1412D4F40 tSink;                  // 0xA0
    char padA8[0x38];
    bool bReady;                            // 0xE0
    bool bDone;                             // 0xE1

    void Complete(void* pRequest, void* pResult);
};

// Under the lock: when not ready, reports error 12 (category 5) to the sink; otherwise clears the pending
// pointer, marks the request done, hands the result to the sink and finishes when the owner's text has -btf in it.
// 0x00000001412D4F40
void Request_1412D4F40::Complete(void* pRequest, void* pResult)
{
    Guard_1412D4F40 tGuard(pLock);
    if (!bReady)
    {
        tSink.OnError(pRequest, 0x50000000Cull, "[INTERNAL] Not Connected.");
        return;
    }
    pPending = nullptr;
    bDone = true;
    tSink.OnDone(pResult);
    if (sub_000000014005F000(pOwner->pText, pOwner->nLength, "-btf", 0, 4) != ~0ull)
        Finish();
}
