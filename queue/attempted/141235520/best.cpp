void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

extern void* g_00000001417DA470[];   // 0x00000001417DA470

struct Field_141235520
{
    virtual void Destroy(unsigned int nFlags);
};

struct Reply_141235520;
extern Reply_141235520* g_0000000141E0FCC0;   // 0x0000000141E0FCC0

// The reply message, built empty on the stack; its three sub-messages are deleted unless it is the default instance.
struct Reply_141235520
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Field_141235520* pFirst;                // 0x18
    Field_141235520* pSecond;               // 0x20
    Field_141235520* pThird;                // 0x28
    unsigned long long n30;                 // 0x30
    int n38;                                // 0x38

    Reply_141235520() : pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        pVtbl = g_00000001417DA470;
        pSecond = nullptr;
        pThird = nullptr;
        n30 = 0;
        n38 = 0;
    }
    ~Reply_141235520()
    {
        pVtbl = g_00000001417DA470;
        if (this != g_0000000141E0FCC0)
        {
            if (pFirst)
                pFirst->Destroy(1);
            if (pSecond)
                pSecond->Destroy(1);
            if (pThird)
                pThird->Destroy(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141235520;
struct ServiceVtbl_141235520
{
    void* apSlots[5];
    bool (*pfnRequest)(Service_141235520* pThis, int nFirst, int nSecond, int nKind, void* pData, Reply_141235520* pReply);   // +0x28
};
struct Service_141235520
{
    const ServiceVtbl_141235520* pVtbl;
};
struct EventSinkHolder
{
    Service_141235520* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141235520
{
    virtual void Slot0();
    virtual void Invoke(Reply_141235520* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141235520
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141235520* Get() { return bOnHeap ? (ICallable_141235520*)(nStorage & ~1ull) : (ICallable_141235520*)this; }
};

struct Request_141235520
{
    int nKind;                              // 0x00
    char _unk0x04[0x18 - 0x04];
    void* pData;                            // 0x18
};

struct Client_141235520
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141235520 tCallback;           // 0x10

    void Run(Request_141235520* pRequest);
};

// Asks the service for the reply to a request into a local reply message and, when it answers, hands the reply to
// this object's callback; then destroys the reply.
// 0x0000000141235520
void Client_141235520::Run(Request_141235520* pRequest)
{
    Reply_141235520 tReply;
    Reply_141235520* pReply = &tReply;
    Service_141235520* pSink = g_0000000141EBC5B8.pSink;
    if (pSink->pVtbl->pfnRequest(pSink, nFirst, nSecond, pRequest->nKind, pRequest->pData, pReply))
        tCallback.Get()->Invoke(pReply);
}
