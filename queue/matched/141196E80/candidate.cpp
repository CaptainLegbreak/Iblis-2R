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
extern void* g_00000001416E4830[];   // 0x00000001416E4830

struct Reply_141196E80;
void sub_000000014113A160(Reply_141196E80* pReply);   // 0x000000014113A160
// iblis: differs this unit's own view of the types; same registers and sizes

// The reply message, built empty on the stack.
struct Reply_141196E80
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    const void* pText20;                    // 0x20
    const void* pText28;                    // 0x28
    const void* pText30;                    // 0x30
    int n38;                                // 0x38

    Reply_141196E80() : pVtbl(g_00000001416E4830), pMetadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        aHasBits[0] = 0;
        nCachedSize = 0;
        p18 = nullptr;
        pText20 = (const void*)g_0000000141CFBD30;
        pText28 = (const void*)g_0000000141CFBD30;
        pText30 = (const void*)g_0000000141CFBD30;
        n38 = 0;
    }
    ~Reply_141196E80() { sub_000000014113A160(this); }
};

struct Service_141196E80
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141196E80* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141196E80* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct ICallable_141196E80
{
    virtual void Slot0();
    virtual void Invoke(Reply_141196E80* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141196E80
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141196E80* Get() { return bOnHeap ? (ICallable_141196E80*)(nStorage & ~1ull) : (ICallable_141196E80*)this; }
};

struct Request_141196E80
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    char _unk0x08[0x10];
    void* pData;                            // 0x18
};

struct Client_141196E80
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141196E80 tCallback;           // 0x10

    void sub_0000000141196E80(Request_141196E80* pRequest);
};

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x0000000141196E80
void Client_141196E80::sub_0000000141196E80(Request_141196E80* pRequest)
{
    Reply_141196E80 tReply;
    if (g_0000000141DCD1E8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
