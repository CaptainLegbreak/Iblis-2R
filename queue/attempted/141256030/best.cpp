// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

extern const void* g_00000001417DC220[];   // 0x00000001417DC220

struct Owned_141256030
{
    virtual void Destroy(unsigned int nFlags);
};

struct Reply_141256030;
extern Reply_141256030* g_0000000141E0FE18;   // 0x0000000141E0FE18: the default instance

// The reply message, built empty on the stack.
struct Reply_141256030
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Owned_141256030* pFirst;                // 0x18
    Owned_141256030* pSecond;               // 0x20
    unsigned long long n28;                 // 0x28

    Reply_141256030() : pVtbl(g_00000001417DC220), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        pSecond = nullptr;
        n28 = 0;
    }
    ~Reply_141256030()
    {
        pVtbl = g_00000001417DC220;
        if (this != g_0000000141E0FE18)
        {
            if (pFirst)
                pFirst->Destroy(1);
            if (pSecond)
                pSecond->Destroy(1);
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141256030
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141256030* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141256030* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141256030
{
    virtual void Slot0();
    virtual void Invoke(Reply_141256030* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141256030
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141256030* Get() { return bOnHeap ? (ICallable_141256030*)(nStorage & ~1ull) : (ICallable_141256030*)this; }
};

struct Request_141256030
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141256030
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141256030 tCallback;           // 0x10

    void sub_0000000141256030(Request_141256030* pRequest);
};

// 0x0000000141256030
void Client_141256030::sub_0000000141256030(Request_141256030* pRequest)
{
    Reply_141256030 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
