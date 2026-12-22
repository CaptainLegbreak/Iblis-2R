void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

struct Message_141255F40
{
    virtual ~Message_141255F40();
};

extern void* g_00000001417DC3E8[];   // 0x00000001417DC3E8

// The reply message, built empty on the stack: two optional sub-messages.
struct Reply_141255F40
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_141255F40* pFirst;              // 0x18
    Message_141255F40* pSecond;             // 0x20

    static Reply_141255F40* default_instance_;   // 0x0000000141E0FE00

    Reply_141255F40() : pVtbl(g_00000001417DC3E8), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        pSecond = nullptr;
    }
    ~Reply_141255F40()
    {
        pVtbl = g_00000001417DC3E8;
        if (this != default_instance_)
        {
            delete pFirst;
            delete pSecond;
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141255F40
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141255F40* pReply);   // slot 5
};
struct EventSinkHolder_141255F40
{
    Service_141255F40* pSink;
};
extern EventSinkHolder_141255F40 g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141255F40
{
    virtual void Slot0();
    virtual void Invoke(Reply_141255F40* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141255F40
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141255F40* Get() { return bOnHeap ? (ICallable_141255F40*)(nStorage & ~1ull) : (ICallable_141255F40*)this; }
};

struct Request_141255F40
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141255F40
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141255F40 tCallback;           // 0x10

    void Run(Request_141255F40* pRequest);
};

// Asks the service for the reply to a request into a local reply message and, when it answers, hands the reply
// to this object's callback; then destroys the reply.
// 0x0000000141255F40
void Client_141255F40::Run(Request_141255F40* pRequest)
{
    Reply_141255F40 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
