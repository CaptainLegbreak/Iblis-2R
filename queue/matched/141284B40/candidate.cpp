// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
void sub_0000000140713320();   // 0x0000000140713320
// iblis: differs this unit's own view of the types; same registers and sizes
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_00000001417EE230[];   // 0x00000001417EE230
// iblis: differs this unit's own view of the types; same registers and sizes

struct Reply_141284B40;
void sub_000000014128C6D0(Reply_141284B40* pReply);   // 0x000000014128C6D0
// iblis: differs this unit's own view of the types; same registers and sizes

// The reply message, built empty on the stack.
struct Reply_141284B40
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    const void* pText18;                    // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28

    Reply_141284B40() : pVtbl((void**)g_00000001417EE230), pMetadata(nullptr)
    {
        sub_0000000140713320();
        aHasBits[0] = 0;
        nCachedSize = 0;
        pText18 = (const void*)g_0000000141DEAF58;
        pText20 = (const void*)g_0000000141DEAF58;
        pText28 = (const void*)g_0000000141DEAF58;
    }
    ~Reply_141284B40() { sub_000000014128C6D0(this); }
};

struct Service_141284B40
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141284B40* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141284B40* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141284B40
{
    virtual void Slot0();
    virtual void Invoke(void* pContext, Reply_141284B40* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141284B40
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141284B40* Get() { return bOnHeap ? (ICallable_141284B40*)(nStorage & ~1ull) : (ICallable_141284B40*)this; }
};

struct RequestOwner_141284B40
{
    char _unk0x00[0x70];
    void* pContext;                         // 0x70
};

struct Request_141284B40
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    RequestOwner_141284B40* pOwner;         // 0x08
    char _unk0x10[8];
    void* pData;                            // 0x18
};

struct Client_141284B40
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141284B40 tCallback;           // 0x10

    void sub_0000000141284B40(Request_141284B40* pRequest);
};

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x0000000141284B40
void Client_141284B40::sub_0000000141284B40(Request_141284B40* pRequest)
{
    Reply_141284B40 tReply;
    g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply);
    void* pContext = pRequest->pOwner->pContext;
    tCallback.Get()->Invoke(pContext, &tReply);
}
