#include <new>
#include "D2R/Allocator.h"
extern "C" int memcmp(const void* pLeft, const void* pRight, unsigned long long nCount);
#pragma intrinsic(memcmp)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A blz string: the buffer is owned when nCapacity is not negative.
template <class T> struct One { T v; };
struct String_141186170
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_141186170()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Fll;
        aBuffer[0] = 0;
    }
    __forceinline ~String_141186170()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// A string's characters without its buffer.
struct StringView_1411DD190
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_1411DD190(const String_141186170& sOther) : pData(sOther.pData), nSize(sOther.nSize) {}
};
__forceinline int Compare_1411DD190(const StringView_1411DD190& sLeft, const String_141186170& sRight)
{
    const unsigned long long nCount = sRight.nSize < sLeft.nSize ? sRight.nSize : sLeft.nSize;
    if (nCount)
    {
        const int nResult = memcmp(sLeft.pData, sRight.pData, nCount);
        if (nResult)
            return nResult;
    }
    return (int)sLeft.nSize - (int)sRight.nSize;
}

// What a call ended with: an error code and a message.
struct RpcResult_1411DD190
{
    unsigned int nCode;                     // 0x00
    String_141186170 sMessage;                      // 0x08

    __forceinline explicit RpcResult_1411DD190(unsigned int nError) : nCode(nError) {}
};

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Metadata_1411DD190
{
    void* pUnknown;                         // 0x00

    __forceinline Metadata_1411DD190() : pUnknown(0) {}
    __forceinline ~Metadata_1411DD190() { sub_0000000140A02FE0(&pUnknown); }
};
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Repeated_1411DD190
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline Repeated_1411DD190() : ppData(0), nSize(0), nAllocated(0), nTotal(0) {}
    __forceinline ~Repeated_1411DD190() { sub_00000001406B4820((Array_1406B4820*)this); }
};
extern const char g_00000001416FB0C8[];   // 0x00000001416FB0C8
// The reply (a generated protobuf message), empty when there is none.
struct Child_1411DD190 { virtual ~Child_1411DD190(); };
struct Deletable_00000001411DA7B0;
extern Deletable_00000001411DA7B0* SubscribeResponse_default_instance_;   // 0x0000000141D20F98
struct Response_1411DD190
{
    const void* pVtbl;                      // 0x00
    Metadata_1411DD190 tUnknown;                    // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_1411DD190* pField18;                      // 0x18

    __forceinline Response_1411DD190() : pVtbl(g_00000001416FB0C8)
    {
        nCachedSize = 0;
        pField18 = nullptr;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_1411DD190()
    {
        pVtbl = g_00000001416FB0C8;
        if ((const void*)this != SubscribeResponse_default_instance_)
        {
            delete pField18;
        }
    }
};

struct PayloadInfo_1411DD190
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};
struct IPayload_1411DD190
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_1411DD190& tResult, const Response_1411DD190& tResponse);
    virtual void GetInfo(PayloadInfo_1411DD190* pInfo) const;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) const;
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Slot_14007FF80;

struct Connection_1411DD190;
// The parser of the reply: a function and the connection it is called with.
struct ParseArguments_1411DD190
{
    char cPlaceholder;
    int nConnection;                        // 0x04

    __forceinline explicit ParseArguments_1411DD190(int nConnection_) : nConnection(nConnection_) {}
};
struct Parse_1411DD190
{
    void (*pfnParse)(int nId, void* pData, void* pContext);
    ParseArguments_1411DD190 tArguments;            // 0x08

    __forceinline Parse_1411DD190(const Parse_1411DD190& o) : pfnParse(o.pfnParse), tArguments(o.tArguments) {}

    __forceinline Parse_1411DD190(void (*pfn)(int, void*, void*), int nConnection) : pfnParse(pfn), tArguments(nConnection) {}
    __forceinline Parse_1411DD190(void (*pfn)(int, void*, void*), const ParseArguments_1411DD190& tArguments_) : pfnParse(pfn), tArguments(tArguments_) {}
};
void sub_00000001412344B0(int nId, void* pData, void* pContext);   // 0x00000001412344B0

extern void* g_00000001416EFB10[];   // 0x00000001416EFB10
struct ParseCallable_1411DD190
{
    void** pVtbl;                           // 0x00
    Parse_1411DD190 tParse;                         // 0x08

    __forceinline ParseCallable_1411DD190(const Parse_1411DD190& tOther) : tParse(tOther) { pVtbl = g_00000001416EFB10; }
};

inline void* AllocPayload_1411DD190(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct CopyInline_1411DD190 {};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0

    // Copies the other callable in place.
    __forceinline Payload_1412F4B00(const Payload_1412F4B00& other, CopyInline_1411DD190)
    {
        nValue = 1;
        const IPayload_1411DD190* pObject = other.Get();
        if (pObject)
        {
            pObject->CopyTo(Reserve(pObject));
        }
    }
    // The place for an object: this slot when it fits, else a block on the heap.
    __forceinline void* Reserve(const IPayload_1411DD190* pObject)
    {
        PayloadInfo_1411DD190 tInfo;
        pObject->GetInfo(&tInfo);
        void* pWhere;
        if (tInfo.bInline && tInfo.nSize <= sizeof(Payload_1412F4B00) && tInfo.nAlign <= 8)
            pWhere = this;
        else
        {
            void* pBlock = AllocPayload_1411DD190(tInfo.nSize);
            pWhere = pBlock;
            if (pBlock != this)
                nValue = (unsigned long long)pBlock | 1;
        }
        return pWhere;
    }
    __forceinline explicit Payload_1412F4B00(const Parse_1411DD190& tParse);
    __forceinline explicit Payload_1412F4B00(Payload_1412F4B00* pMoved);
    __forceinline ~Payload_1412F4B00()
    {
        IPayload_1411DD190* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }

    IPayload_1411DD190* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_1411DD190*)(nValue & ~1ull) : (IPayload_1411DD190*)this; }
    void operator()(const RpcResult_1411DD190& tResult, const Response_1411DD190& tResponse) const { Get()->Invoke(tResult, tResponse); }
};
// The caller's callback behind the handler's own callable.
struct Record_141185AC0
{
    const void* pVtbl;                      // 0x00
    Payload_1412F4B00 tPayload;             // 0x08

    Record_141185AC0(Slot_14007FF80&& other);   // 0x0000000141185AC0
};
__forceinline Payload_1412F4B00::Payload_1412F4B00(const Parse_1411DD190& tParse)
{
    nValue = 1;
    new (this) ParseCallable_1411DD190(tParse);
}
__forceinline Payload_1412F4B00::Payload_1412F4B00(Payload_1412F4B00* pMoved)
{
    Payload_1412F4B00* const& p = pMoved;
    nValue = 1;
    if (p->Get())
    {
        void* pWhere = AllocPayload_1411DD190(sizeof(Record_141185AC0));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Record_141185AC0((Slot_14007FF80&&)*p);
    }
}
__forceinline Payload_1412F4B00 Wrap_1411DD190(Payload_1412F4B00 tCallback) { return Payload_1412F4B00(&tCallback); }

extern void* g_00000001416FB458[];   // 0x00000001416FB458
// Waits for the reply, parses it and hands it to the caller's callback.
struct ResponseHandler_1411DD190
{
    void** pVtbl;                           // 0x00
    Payload_1412F4B00 tDone;                // 0x08
    Payload_1412F4B00 tParse;               // 0x30

    __forceinline ResponseHandler_1411DD190(const Payload_1412F4B00& tParse_, const Payload_1412F4B00& tDone_)
        : pVtbl(g_00000001416FB458), tDone(tDone_, CopyInline_1411DD190()), tParse(tParse_, CopyInline_1411DD190()) {}
    static void* operator new(size_t nSize) noexcept
    {
        void* pMemory = GetAllocator()->Allocate(nSize, 16);
        if (!pMemory)
            return nullptr;
        return pMemory;
    }
};

struct ResponseQueue_141186170;
struct ResponseHandler_141186170;
unsigned int sub_00000001410C90D0(ResponseQueue_141186170*, ResponseHandler_141186170*);   // 0x00000001410C90D0

struct IConnection_1411DD190
{
    virtual ResponseQueue_141186170* GetResponses();
    virtual bool IsReady();
};
struct IMessage_1411DD190;

extern void* g_00000001416FCA28[];   // 0x00000001416FCA28
struct Message_1411E8CE0;
void sub_00000001411E8CE0(Message_1411E8CE0* pThis);   // 0x00000001411E8CE0
struct RepeatedField_1411DD190
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_1411DD190() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
};
// The header sent ahead of a request (a generated protobuf message).
struct Message_1411E8CE0
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char unk0x18[0x10];
    unsigned int nToken;                    // 0x28
    char unk0x2C[4];
    RepeatedField_1411DD190 tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_1411DD190 tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_1411DD190 tField78;               // 0x78
    RepeatedField_1411DD190 tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_1411E8CE0() : pVtbl(g_00000001416FCA28), pMetadata(nullptr) { sub_00000001411E8CE0(this); }
    ~Message_1411E8CE0();   // 0x00000001411E8D50
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_00000001410E0850(Message_1411E8CE0* pThis, const String_141186170& sValue);   // 0x00000001410E0850

struct IRpcClient_1411DD190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_1411DD190* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_1411E8CE0* pHeader, const IMessage_1411DD190* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_1411DD190* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern String_141186170 g_0000000141DCD2E0;   // 0x0000000141DCD2E0

// Calls method 1 of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x00000001411DD190
void sub_00000001411DD190(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411DD190* pRequest, const Payload_1412F4B00& tCallback)
{
    const unsigned int& nTo = nConnection;
    IConnection_1411DD190* pConnection = g_0000000141DCD1E8.pSink->GetConnection(nTo);
    if (!pConnection)
    {
        tCallback(RpcResult_1411DD190(0xBD3), Response_1411DD190());
        return;
    }
    ResponseQueue_141186170* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_1411DD190(0x76C), Response_1411DD190());
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_1411DD190(0xBCD), Response_1411DD190());
        return;
    }
    ResponseHandler_1411DD190* pHandler = new ResponseHandler_1411DD190(Payload_1412F4B00(Parse_1411DD190(sub_00000001412344B0, nTo)), Wrap_1411DD190(tCallback));
    unsigned int nToken = sub_00000001410C90D0(pResponses, reinterpret_cast<ResponseHandler_141186170*>(pHandler));
    Message_1411E8CE0 tHeader;
    tHeader.SetToken(nToken);
    if (Compare_1411DD190(sTarget, g_0000000141DCD2E0) != 0)
        sub_00000001410E0850(&tHeader, sTarget);
    g_0000000141DCD1E8.pSink->Send(0xDD1CE7C2, 1, nTo, &tHeader, pRequest);
}
