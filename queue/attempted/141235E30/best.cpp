void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

extern void* g_00000001417D9568[];   // 0x00000001417D9568

// A sub-message owned by the reply, deleted through its virtual destructor.
struct Message_141235E30
{
    virtual void Destroy(unsigned int nFlags);
};

// The reply message, built empty on the stack.
struct Reply_141235E30
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_141235E30* pFirst;              // 0x18
    Message_141235E30* pSecond;             // 0x20
    Message_141235E30* pThird;              // 0x28
    Message_141235E30* pFourth;             // 0x30
    unsigned long long n38;                 // 0x38
    int n40;                                // 0x40

    Reply_141235E30() : pVtbl(g_00000001417D9568), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        pFourth = nullptr;
        n38 = 0;
        n40 = 0;
    }
    ~Reply_141235E30();
};
extern Reply_141235E30* g_0000000141E0FCA0;   // 0x0000000141E0FCA0

inline Reply_141235E30::~Reply_141235E30()
{
    pVtbl = g_00000001417D9568;
    if (this != g_0000000141E0FCA0)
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

struct Service_141235E30
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141235E30* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141235E30* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141235E30
{
    virtual void Slot0();
    virtual void Invoke(Reply_141235E30* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141235E30
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141235E30* Get() { return bOnHeap ? (ICallable_141235E30*)(nStorage & ~1ull) : (ICallable_141235E30*)this; }
};

struct Request_141235E30
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141235E30
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141235E30 tCallback;           // 0x10

    void sub_0000000141235E30(Request_141235E30* pRequest);
};

// Asks the service for the reply to a request; when it answers, hands the reply to the callback.
// 0x0000000141235E30
void Client_141235E30::sub_0000000141235E30(Request_141235E30* pRequest)
{
    Reply_141235E30 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
