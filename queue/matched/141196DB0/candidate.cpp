// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
// iblis: differs this unit's own view of the types; same registers and sizes
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern void* g_00000001416E4538[];   // 0x00000001416E4538

struct Reply_141196DB0;
void sub_000000014113AD90(Reply_141196DB0* pReply);   // 0x000000014113AD90
// iblis: differs this unit's own view of the types; same registers and sizes

// The reply message, built empty on the stack.
struct Reply_141196DB0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    unsigned long long n28;                 // 0x28

    Reply_141196DB0() : pVtbl(g_00000001416E4538), pMetadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        aHasBits[0] = 0;
        nCachedSize = 0;
        p18 = nullptr;
        pText20 = (const void*)g_0000000141CFBD30;
        n28 = 0;
    }
    ~Reply_141196DB0() { sub_000000014113AD90(this); }
};

struct Service_141196DB0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141196DB0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141196DB0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct ICallable_141196DB0
{
    virtual void Slot0();
    virtual void Invoke(Reply_141196DB0* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141196DB0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141196DB0* Get() { return bOnHeap ? (ICallable_141196DB0*)(nStorage & ~1ull) : (ICallable_141196DB0*)this; }
};

struct Request_141196DB0
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    char _unk0x08[0x10];
    void* pData;                            // 0x18
};

struct Client_141196DB0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141196DB0 tCallback;           // 0x10

    void sub_0000000141196DB0(Request_141196DB0* pRequest);
};

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x0000000141196DB0
void Client_141196DB0::sub_0000000141196DB0(Request_141196DB0* pRequest)
{
    Reply_141196DB0 tReply;
    if (g_0000000141DCD1E8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
