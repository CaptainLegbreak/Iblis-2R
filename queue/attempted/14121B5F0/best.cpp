// Asks the service for a reply to a request (its two ids from this object, the request's kind and data) into a local
// reply message, hands the reply to this object's callback when the service answered, then destroys it.
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

extern const char g_00000001417D19B8[];   // 0x00000001417D19B8

struct Owned_1411BF450;

// The reply message: a generated message with an owned submessage and one string field, built empty on the stack.
struct Message_1411BF450
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Owned_1411BF450* pOwned;                // 0x18
    ProtoString_1413B9650* pString20;       // 0x20
    unsigned long long n28;                 // 0x28

    Message_1411BF450() : pVtbl(g_00000001417D19B8), pMetadata(nullptr)
    {
        nCachedSize = 0;
        sub_0000000140713320();
        pOwned = nullptr;
        pString20 = g_0000000141DEAF58;
        n28 = 0;
        aHasBits[0] = 0;
    }
    ~Message_1411BF450();   // 0x00000001411BF450
};

struct Service_14121B5F0;
typedef bool (*RequestFn_14121B5F0)(Service_14121B5F0* pThis, int nFirst, int nSecond, int nKind, void* pData, Message_1411BF450* pReply);
struct ServiceVtbl_14121B5F0
{
    void* apSlots[5];
    RequestFn_14121B5F0 pfnRequest;         // slot 5
};
struct Service_14121B5F0
{
    const ServiceVtbl_14121B5F0* pVtbl;
};
struct EventSinkHolder
{
    Service_14121B5F0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_14121B5F0
{
    virtual void Slot0();
    virtual void Invoke(Message_1411BF450* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_14121B5F0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_14121B5F0* Get() { return bOnHeap ? (ICallable_14121B5F0*)(nStorage & ~1ull) : (ICallable_14121B5F0*)this; }
};

struct Request_14121B5F0
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_14121B5F0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_14121B5F0 tCallback;           // 0x10

    void Run(Request_14121B5F0* pRequest);
};

// 0x000000014121B5F0
void Client_14121B5F0::Run(Request_14121B5F0* pRequest)
{
    Message_1411BF450 tReply;
    Message_1411BF450* pReply = &tReply;
    Service_14121B5F0* pSink = g_0000000141EBC5B8.pSink;
    RequestFn_14121B5F0 pfnRequest = pSink->pVtbl->pfnRequest;
    if (pfnRequest(pSink, nFirst, nSecond, pRequest->nKind, pRequest->pData, pReply))
        tCallback.Get()->Invoke(&tReply);
}
