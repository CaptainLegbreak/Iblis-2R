// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message; when the service answers, hands the reply to this object's callback, then destroys it.
// The same shape as 0x1412287F0, with a reply that also owns a sub-message.
struct Element_140724520;
struct Array_140724520
{
    Element_140724520** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nTotal;                             // 0x10
};
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

extern void* g_00000001417F2A48[];   // 0x00000001417F2A48
// iblis: differs the global is a byte block in the verified tree; this unit uses pointer-size slots at the same address.

struct Message_141223260
{
    virtual ~Message_141223260();
};

struct Reply_141223260;
extern Reply_141223260* g_0000000141E104D0;   // 0x0000000141E104D0

// The reply message, built empty on the stack.
struct Reply_141223260
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_141223260* pSub;                // 0x18
    Array_140724520 tItems;                 // 0x20
    int n38;                                // 0x38

    Reply_141223260() : pVtbl(g_00000001417F2A48), pMetadata(nullptr)
    {
        tItems.ppData = nullptr;
        tItems.nSize = 0;
        tItems.nCount = 0;
        tItems.nTotal = 0;
        aHasBits[0] = 0;
        nCachedSize = 0;
        pSub = nullptr;
        n38 = 0;
    }
    ~Reply_141223260()
    {
        pVtbl = g_00000001417F2A48;
        if (this != g_0000000141E104D0)
            delete pSub;
        sub_0000000140724520(&tItems);
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Service_141223260;
typedef bool (*RequestFn_141223260)(Service_141223260* pThis, int nFirst, int nSecond, int nKind, void* pData, Reply_141223260* pReply);
struct ServiceVtbl_141223260
{
    void* aSlots[5];
    RequestFn_141223260 pfnRequest;         // slot 5
};
struct Service_141223260
{
    const ServiceVtbl_141223260* pVtbl;
};
struct EventSinkHolder
{
    Service_141223260* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141223260
{
    virtual void Slot0();
    virtual void Invoke(Reply_141223260* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141223260
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141223260* Get() { return bOnHeap ? (ICallable_141223260*)(nStorage & ~1ull) : (ICallable_141223260*)this; }
};

struct Request_141223260
{
    int nKind;                              // 0x00
    char _unk0x04[0x14];
    void* pData;                            // 0x18
};

struct Client_141223260
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141223260 tCallback;           // 0x10

    void Run(Request_141223260* pRequest);
};

// 0x0000000141223260
void Client_141223260::Run(Request_141223260* pRequest)
{
    Reply_141223260 tReply;
    if (g_0000000141EBC5B8.pSink->pVtbl->pfnRequest(g_0000000141EBC5B8.pSink, nFirst, nSecond, pRequest->nKind, pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
