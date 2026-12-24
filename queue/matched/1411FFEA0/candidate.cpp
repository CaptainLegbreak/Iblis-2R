// iblis: std:c++17
// Asks the service for the reply to a request (its two ids from this object, the request's kind and data) into a
// local reply message, and hands the reply to this object's callback when the call succeeded.
#include "D2R/Allocator.h"
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* pMetadata);   // 0x0000000140A02FE0
struct ProtoString_14132B2C0;
struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416E6B38[];   // 0x00000001416E6B38

struct Message_141147350
{
    void SharedDtor();   // 0x0000000141147350
};

struct Repeated_141147200
{
    void* pArena;                           // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nTotal;                             // 0x10

    Repeated_141147200() : pArena(nullptr), nSize(0), nCount(0), nTotal(0) {}
    ~Repeated_141147200() { sub_00000001406B4820((Array_1406B4820*)this); }
};

struct Metadata_141147200
{
    void* p;

    Metadata_141147200() : p(nullptr) {}
    ~Metadata_141147200() { sub_0000000140A02FE0(this); }
};

struct Field_141147200
{
    void* pData;                            // 0x00
    void* p08;                              // 0x08

    Field_141147200() : pData(nullptr), p08(nullptr) {}
    ~Field_141147200()
    {
        void* pMemory = pData;
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

struct Base_141147200
{
    const void* pVtbl;

    Base_141147200() { pVtbl = g_00000001416E6B38; }
};

// The reply message (its constructor is 0x141147200, its destructor 0x1411472D0), built empty on the stack.
struct Message_141147200 : Base_141147200
{
    Metadata_141147200 tMetadata;           // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    Repeated_141147200 tRepeated;           // 0x20
    void* p38;                              // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    Field_141147200 tField;                 // 0x48
    ProtoString_14132B2C0* pString58;       // 0x58
    ProtoString_14132B2C0* pString60;       // 0x60
    ProtoString_14132B2C0* pString68;       // 0x68
    ProtoString_14132B2C0* pString70;       // 0x70
    bool b78;                               // 0x78

    Message_141147200()
    {
        ::google::protobuf::internal::GetEmptyString();
        aHasBits[0] = 0;
        nCachedSize = 0;
        pString40 = g_0000000141CFBD30;
        pString58 = g_0000000141CFBD30;
        pString60 = g_0000000141CFBD30;
        pString68 = g_0000000141CFBD30;
        pString70 = g_0000000141CFBD30;
        p38 = nullptr;
        p18 = nullptr;
        b78 = false;
    }
    ~Message_141147200()
    {
        pVtbl = g_00000001416E6B38;
        ((Message_141147350*)this)->SharedDtor();
    }
};

struct Service_1411FFEA0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Request(int nFirst, int nSecond, int nKind, void* pData, Message_141147200* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411FFEA0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

struct ICallable_1411FFEA0
{
    virtual void Slot0();
    virtual void Invoke(Message_141147200* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1411FFEA0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1411FFEA0* Get() { return bOnHeap ? (ICallable_1411FFEA0*)(nStorage & ~1ull) : (ICallable_1411FFEA0*)this; }
};

struct Request_1411FFEA0
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    char _unk0x08[0x10];
    void* pData;                            // 0x18
};

struct Client_1411FFEA0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1411FFEA0 tCallback;           // 0x10

    void sub_00000001411FFEA0(Request_1411FFEA0* pRequest);
};

// non-original: passes the kind on through a local; the original probably calls an accessor here
__forceinline int ByValue(int nValue)
{
    int nLocal = nValue;
    int& rLocal = nLocal;
    return rLocal;
}

// 0x00000001411FFEA0
void Client_1411FFEA0::sub_00000001411FFEA0(Request_1411FFEA0* pRequest)
{
    Message_141147200 tReply;
    if (g_0000000141DCD1E8.pSink->Request(nFirst, nSecond, ByValue(pRequest->nKind), pRequest->pData, &tReply))
        tCallback.Get()->Invoke(&tReply);
}
