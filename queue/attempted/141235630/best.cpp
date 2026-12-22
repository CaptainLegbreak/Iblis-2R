void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

extern void* g_00000001417D9140[];   // 0x00000001417D9140

struct SubMessage_141235630
{
    virtual ~SubMessage_141235630();
};

struct Reply_141235630;
extern Reply_141235630* g_0000000141E0FC90;   // 0x0000000141E0FC90

// The reply message, built empty on the stack: four optional submessages.
struct Reply_141235630
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    SubMessage_141235630* pFirst;           // 0x18
    SubMessage_141235630* pSecond;          // 0x20
    SubMessage_141235630* pThird;           // 0x28
    SubMessage_141235630* pFourth;          // 0x30

    Reply_141235630() : pVtbl(g_00000001417D9140), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        pFourth = nullptr;
    }
    ~Reply_141235630()
    {
        pVtbl = g_00000001417D9140;
        if (this != g_0000000141E0FC90)
        {
            delete pFirst;
            delete pSecond;
            delete pThird;
            delete pFourth;
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141235630
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141235630* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141235630* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141235630
{
    virtual void Slot0();
    virtual void Invoke(Reply_141235630* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141235630
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141235630* Get() { return bOnHeap ? (ICallable_141235630*)(nStorage & ~1ull) : (ICallable_141235630*)this; }
};

struct Request_141235630
{
    int nKind;                              // 0x00
    char _unk0x04[0x18 - 0x04];
    void* pData;                            // 0x18
};

struct Client_141235630
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141235630 tCallback;           // 0x10

    void sub_0000000141235630(Request_141235630* pRequest);
};

// Asks the service for the reply to a request and, when it has one, hands it to the callback.
// 0x0000000141235630
void Client_141235630::sub_0000000141235630(Request_141235630* pRequest)
{
    Reply_141235630 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
