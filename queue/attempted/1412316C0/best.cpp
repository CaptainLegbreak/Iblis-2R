// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback. Then destroys the reply.
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

extern char g_00000001417DB790[];   // 0x00000001417DB790

struct Deletable_1412316C0
{
    virtual void Destroy(int nFlags);
};

struct Message_1411FC360;
extern Message_1411FC360* g_0000000141E0FDC0;   // 0x0000000141E0FDC0
// iblis: differs the default instance of this message; only compared by address here

// The reply message, built empty on the stack; three owned sub-messages, deleted unless this is the default instance.
struct Reply_1412316C0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Deletable_1412316C0* pFirst;            // 0x18
    Deletable_1412316C0* pSecond;           // 0x20
    Deletable_1412316C0* pThird;            // 0x28
    int n30;                                // 0x30

    Reply_1412316C0() : pVtbl(g_00000001417DB790), pMetadata(nullptr)
    {
        aHasBits[0] = 0;
        nCachedSize = 0;
        pFirst = nullptr;
        pSecond = nullptr;
        pThird = nullptr;
        n30 = 0;
    }
    ~Reply_1412316C0()
    {
        pVtbl = g_00000001417DB790;
        if ((void*)this != (void*)g_0000000141E0FDC0)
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

struct Service_1412316C0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1412316C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1412316C0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_1412316C0
{
    virtual void Slot0();
    virtual void Invoke(Reply_1412316C0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1412316C0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1412316C0* Get() { return bOnHeap ? (ICallable_1412316C0*)(nStorage & ~1ull) : (ICallable_1412316C0*)this; }
};

struct Request_1412316C0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_1412316C0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1412316C0 tCallback;           // 0x10

    void sub_00000001412316C0(Request_1412316C0* pRequest);
};

// 0x00000001412316C0
void Client_1412316C0::sub_00000001412316C0(Request_1412316C0* pRequest)
{
    Reply_1412316C0 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
