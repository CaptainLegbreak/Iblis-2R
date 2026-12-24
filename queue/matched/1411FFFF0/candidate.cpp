// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs this unit's own view of the types; same registers and sizes
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_0000000141700C00[];   // 0x0000000141700C00

struct Reply_1411FFFF0;
void sub_0000000141207B80(Reply_1411FFFF0* pReply);   // 0x0000000141207B80
// iblis: differs this unit's own view of the types; same registers and sizes

// The reply message, built empty on the stack.
struct Reply_1411FFFF0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    const void* pText18;                    // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28

    Reply_1411FFFF0() : pVtbl(g_0000000141700C00), pMetadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        aHasBits[0] = 0;
        nCachedSize = 0;
        pText18 = (const void*)g_0000000141CFBD30;
        pText20 = (const void*)g_0000000141CFBD30;
        pText28 = (const void*)g_0000000141CFBD30;
    }
    ~Reply_1411FFFF0() { sub_0000000141207B80(this); }
};

struct Service_1411FFFF0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1411FFFF0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411FFFF0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct ICallable_1411FFFF0
{
    virtual void Slot0();
    virtual void Invoke(void* pContext, Reply_1411FFFF0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1411FFFF0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1411FFFF0* Get() { return bOnHeap ? (ICallable_1411FFFF0*)(nStorage & ~1ull) : (ICallable_1411FFFF0*)this; }
};

struct RequestOwner_1411FFFF0
{
    char _unk0x00[0x70];
    void* pContext;                         // 0x70
};

struct Request_1411FFFF0
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    RequestOwner_1411FFFF0* pOwner;         // 0x08
    char _unk0x10[8];
    void* pData;                            // 0x18
};

struct Client_1411FFFF0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1411FFFF0 tCallback;           // 0x10

    void sub_00000001411FFFF0(Request_1411FFFF0* pRequest);
};

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x00000001411FFFF0
void Client_1411FFFF0::sub_00000001411FFFF0(Request_1411FFFF0* pRequest)
{
    Reply_1411FFFF0 tReply;
    g_0000000141DCD1E8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply);
    void* pContext = pRequest->pOwner->pContext;
    tCallback.Get()->Invoke(pContext, &tReply);
}
