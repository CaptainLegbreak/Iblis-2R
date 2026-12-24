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
extern void* g_00000001416EECB8[];   // 0x00000001416EECB8

struct Reply_1411D1960;
void sub_000000014117AD70(Reply_1411D1960* pReply);   // 0x000000014117AD70
// iblis: differs this unit's own view of the types; same registers and sizes

// The reply message, built empty on the stack.
struct Reply_1411D1960
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* aItems[2];                        // 0x18
    const void* pText28;                    // 0x28

    Reply_1411D1960() : pVtbl(g_00000001416EECB8), pMetadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        aHasBits[0] = 0;
        nCachedSize = 0;
        aItems[0] = nullptr;
        aItems[1] = nullptr;
        pText28 = (const void*)g_0000000141CFBD30;
    }
    ~Reply_1411D1960() { sub_000000014117AD70(this); }
};

struct Service_1411D1960
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1411D1960* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411D1960* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct ICallable_1411D1960
{
    virtual void Slot0();
    virtual void Invoke(Reply_1411D1960* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1411D1960
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1411D1960* Get() { return bOnHeap ? (ICallable_1411D1960*)(nStorage & ~1ull) : (ICallable_1411D1960*)this; }
};

struct Request_1411D1960
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    char _unk0x08[0x10];
    void* pData;                            // 0x18
};

struct Client_1411D1960
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1411D1960 tCallback;           // 0x10

    void sub_00000001411D1960(Request_1411D1960* pRequest);
};

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x00000001411D1960
void Client_1411D1960::sub_00000001411D1960(Request_1411D1960* pRequest)
{
    Reply_1411D1960 tReply;
    if (g_0000000141DCD1E8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
