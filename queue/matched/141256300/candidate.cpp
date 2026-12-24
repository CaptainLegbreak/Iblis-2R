// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
// iblis: differs this unit's own view of the types; same registers and sizes
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_00000001417DC188[];   // 0x00000001417DC188

struct Reply_141256300;
void sub_00000001411FF5B0(Reply_141256300* pReply);   // 0x00000001411FF5B0
// iblis: differs this unit's own view of the types; same registers and sizes

// The reply message, built empty on the stack.
struct Reply_141256300
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    void* aItems[2];                        // 0x18
    const void* pText28;                    // 0x28

    Reply_141256300() : pVtbl(g_00000001417DC188), pMetadata(nullptr)
    {
        ::google::protobuf::internal::GetEmptyString();
        aHasBits[0] = 0;
        nCachedSize = 0;
        aItems[0] = nullptr;
        aItems[1] = nullptr;
        pText28 = (const void*)g_0000000141DEAF58;
    }
    ~Reply_141256300() { sub_00000001411FF5B0(this); }
};

struct Service_141256300
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Reply_141256300* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_141256300* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_141256300
{
    virtual void Slot0();
    virtual void Invoke(Reply_141256300* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_141256300
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_141256300* Get() { return bOnHeap ? (ICallable_141256300*)(nStorage & ~1ull) : (ICallable_141256300*)this; }
};

struct Request_141256300
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    char _unk0x08[0x10];
    void* pData;                            // 0x18
};

struct Client_141256300
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_141256300 tCallback;           // 0x10

    void sub_0000000141256300(Request_141256300* pRequest);
};

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x0000000141256300
void Client_141256300::sub_0000000141256300(Request_141256300* pRequest)
{
    Reply_141256300 tReply;
    if (g_0000000141EBC5B8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
