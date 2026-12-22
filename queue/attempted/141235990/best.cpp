struct IDeletable_1411F2FE0 { virtual void Destroy(int bFree); };
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern void* g_0000000141E0FCB8;   // 0x0000000141E0FCC8
extern void* g_00000001417D9860[];   // 0x00000001417DA768

// The reply message, built empty on the stack.
struct Reply_141235990
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    IDeletable_1411F2FE0* pFirst;           // 0x18
    IDeletable_1411F2FE0* pSecond;          // 0x20
    IDeletable_1411F2FE0* pThird;           // 0x28
    IDeletable_1411F2FE0* pFourth;          // 0x30
    void* p38;                              // 0x38
    int n40;                                // 0x40

    Reply_141235990()
    {
        pMetadata = nullptr;
        aHasBits[0] = 0;
        nCachedSize = 0;
        pVtbl = g_00000001417D9860;
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        pFourth = nullptr;
        p38 = nullptr;
        n40 = 0;
    }
    ~Reply_141235990()
    {
        pVtbl = g_00000001417D9860;
        if (this != g_0000000141E0FCB8)
        {
            if (pFirst)
                pFirst->Destroy(1);
            if (pSecond)
                pSecond->Destroy(1);
            if (pThird)
                pThird->Destroy(1);
            if (pFourth)
                pFourth->Destroy(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141235990
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141235990* pReply);   // slot 5
};
struct EventSinkHolder_141235990
{
    Service_141235990* pSink;
};
extern EventSinkHolder_141235990 g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141235990
{
    virtual void Slot0();
    virtual void Invoke(Reply_141235990* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141235990
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141235990* Get() { return bOnHeap ? (ICallable_141235990*)(nStorage & ~1ull) : (ICallable_141235990*)this; }
};

struct Request_141235990
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141235990
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141235990 tCallback;           // 0x10

    void sub_0000000141235990(Request_141235990* pRequest);
};

// Asks the service for the reply to a request into a local reply message and, when it answers, hands the reply to
// this object's callback.
// 0x0000000141235990
void Client_141235990::sub_0000000141235990(Request_141235990* pRequest)
{
    Reply_141235990 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
