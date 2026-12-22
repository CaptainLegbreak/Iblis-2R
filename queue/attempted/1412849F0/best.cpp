#include "D2R/Allocator.h"
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417D4090[];   // 0x00000001417D4090

struct Message_1411CBAB0
{
    void SharedDtor();   // 0x00000001411CBAB0
};

struct Repeated_1411CB960
{
    void* pArena;                           // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
    int nTotal;                             // 0x10

    Repeated_1411CB960() : pArena(nullptr), nSize(0), nCount(0), nTotal(0) {}
    ~Repeated_1411CB960() { sub_0000000140724520((Array_140724520*)this); }
};

struct Metadata_1411CB960
{
    void* p;

    Metadata_1411CB960() : p(nullptr) {}
    ~Metadata_1411CB960() { sub_0000000140A7CCF0(this); }
};

struct Field_1411CB960
{
    void* pData;                            // 0x00
    void* p08;                              // 0x08

    Field_1411CB960() : pData(nullptr), p08(nullptr) {}
    ~Field_1411CB960()
    {
        void* pMemory = pData;
        IAllocator* pAllocator = GetAllocator();
        if (pMemory)
            pAllocator->Free(pMemory);
    }
};

struct Base_1411CB960
{
    const void* pVtbl;

    Base_1411CB960() { pVtbl = g_00000001417D4090; }
};

// The reply message (its constructor is 0x1411CB960, its destructor 0x1411CBA30), built empty on the stack.
struct Message_1411CB960 : Base_1411CB960
{
    Metadata_1411CB960 tMetadata;           // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    Repeated_1411CB960 tRepeated;           // 0x20
    void* p38;                              // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    Field_1411CB960 tField;                 // 0x48
    ProtoString_1413B9650* pString58;       // 0x58
    ProtoString_1413B9650* pString60;       // 0x60
    ProtoString_1413B9650* pString68;       // 0x68
    ProtoString_1413B9650* pString70;       // 0x70
    bool b78;                               // 0x78

    Message_1411CB960()
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        aHasBits[0] = 0;
        nCachedSize = 0;
        pString40 = pEmpty;
        pString58 = pEmpty;
        pString60 = pEmpty;
        pString68 = pEmpty;
        pString70 = pEmpty;
        p38 = nullptr;
        p18 = nullptr;
        b78 = false;
    }
    ~Message_1411CB960()
    {
        pVtbl = g_00000001417D4090;
        ((Message_1411CBAB0*)this)->SharedDtor();
    }
};

struct Request_1412849F0
{
    int nKind;                              // 0x00
    char _unk0x04[4];
    void* p08;                              // 0x08
    char _unk0x10[8];
    void* pData;                            // 0x18
};

struct Service_1412849F0;
struct ServiceVtbl_1412849F0
{
    void* apSlots[5];
    bool (*pfnRequest)(Service_1412849F0* pThis, int nFirst, int nSecond, int nKind, void* pData, Message_1411CB960* pReply);
};
struct Service_1412849F0
{
    ServiceVtbl_1412849F0* pVtbl;           // 0x00
    bool Request(int nFirst, int nSecond, int nKind, void* pData, Message_1411CB960* pReply)
    {
        bool (*pfnRequest)(Service_1412849F0*, int, int, int, void*, Message_1411CB960*) = pVtbl->pfnRequest;
        return pfnRequest(this, nFirst, nSecond, nKind, pData, pReply);
    }
};
struct EventSinkHolder
{
    Service_1412849F0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct ICallable_1412849F0
{
    virtual void Slot0();
    virtual void Invoke(Message_1411CB960* pReply);
};

// A function object: the callable lives inline, or on the heap when the low bit of the first word is set.
struct Function_1412849F0
{
    union
    {
        unsigned long long nStorage;        // 0x00
        unsigned char bOnHeap : 1;          // 0x00
    };

    ICallable_1412849F0* Get() { return bOnHeap ? (ICallable_1412849F0*)(nStorage & ~1ull) : (ICallable_1412849F0*)this; }
};



struct Client_1412849F0
{
    char _unk0x00[8];
    int nFirst;                             // 0x08
    int nSecond;                            // 0x0C
    Function_1412849F0 tCallback;           // 0x10

    void sub_00000001412849F0(Request_1412849F0* pRequest);
};

inline bool Ask(Service_1412849F0* p, int a, int b, Request_1412849F0* r, Message_1411CB960* m) { bool (*pfn)(Service_1412849F0*, int, int, int, void*, Message_1411CB960*) = p->pVtbl->pfnRequest; return pfn(p, a, b, r->nKind, r->pData, m); }
inline bool Ask2(int a, int b, int c, void* d, Message_1411CB960* m) { Service_1412849F0* p = g_0000000141EBC5B8.pSink; bool (*pfn)(Service_1412849F0*, int, int, int, void*, Message_1411CB960*) = p->pVtbl->pfnRequest; return pfn(p, a, b, c, d, m); }
inline bool Ask3(int a, int b, int c, void* d, Message_1411CB960& m) { Service_1412849F0* p = g_0000000141EBC5B8.pSink; bool (*pfn)(Service_1412849F0*, int, int, int, void*, Message_1411CB960*) = p->pVtbl->pfnRequest; return pfn(p, a, b, c, d, &m); }
// Asks the service for the reply to a request into a local reply message and, when there is one, hands it to this object's
// callback, then destroys it.
// 0x00000001412849F0
void Client_1412849F0::sub_00000001412849F0(Request_1412849F0* pRequest)
{
    Message_1411CB960 tReply;
    Message_1411CB960* pReply = &tReply;
    void* pData = pRequest->pData;
    Service_1412849F0* pSink = g_0000000141EBC5B8.pSink;
    if (pSink->Request(nFirst, nSecond, pRequest->nKind, pData, pReply))
        tCallback.Get()->Invoke(&tReply);
}
