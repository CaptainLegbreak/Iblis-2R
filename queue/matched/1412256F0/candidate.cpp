#include <new>
#include "D2R/Allocator.h"
extern "C" void* memset(void* pTo, int nValue, size_t nSize);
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A blz string: the buffer is owned when nCapacity is not negative.
template <class T> struct One { T v; };
struct String_14120A9B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline String_14120A9B0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Fll;
        aBuffer[0] = 0;
    }
    __forceinline ~String_14120A9B0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A string's characters without its buffer.
struct StringView_1412256F0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_1412256F0(const String_14120A9B0& sOther) : pData(sOther.pData), nSize(sOther.nSize) {}
};
__forceinline int Compare_1412256F0(const StringView_1412256F0& sLeft, const String_14120A9B0& sRight)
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
struct RpcResult_1412256F0
{
    unsigned int nCode;                     // 0x00
    String_14120A9B0 sMessage;                      // 0x08

    __forceinline explicit RpcResult_1412256F0(unsigned int nError) : nCode(nError) {}
};

extern void* g_00000001417E1380[];   // 0x00000001417E1380
// The reply (a generated protobuf message), empty when there is none.
struct Message_141226EB0;
void sub_0000000141226EB0(Message_141226EB0* pMessage);   // 0x0000000141226EB0
struct ProtoString_1413B9650;
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320
struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    static void operator delete(void* pMemory) { GetAllocator()->Free(pMemory); }
};
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Response_1412256F0
{
    const void* pVtbl;                      // 0x00
    void* pUnknown;                         // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int nField18;                           // 0x18
    int nField1C;                           // 0x1C
    ProtoString_1413B9650* pString20;       // 0x20
    ProtoString_1413B9650* pString28;       // 0x28

    __forceinline Response_1412256F0() : pVtbl(g_00000001417E1380), pUnknown(nullptr)
    {
        sub_0000000140713320();
        nCachedSize = 0;
        pString20 = g_0000000141DEAF58;
        pString28 = g_0000000141DEAF58;
        nField18 = 0;
        nField1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    __forceinline ~Response_1412256F0() { sub_0000000141226EB0(reinterpret_cast<Message_141226EB0*>(this)); }
};

struct PayloadInfo_1412256F0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};
struct IPayload_1412256F0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_1412256F0& tResult, const Response_1412256F0& tResponse);
    virtual void GetInfo(PayloadInfo_1412256F0* pInfo) const;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) const;
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_14008F8C0;

struct Connection_1412256F0;
// The parser of the reply: a function and the connection it is called with.
struct ParseArguments_1412256F0
{
    char cPlaceholder;
    int nConnection;                        // 0x04

    __forceinline explicit ParseArguments_1412256F0(int nConnection_) : nConnection(nConnection_) {}
};
struct Parse_1412256F0
{
    void (*pfnParse)(int nId, void* pData, void* pContext);
    ParseArguments_1412256F0 tArguments;            // 0x08

    __forceinline Parse_1412256F0(const Parse_1412256F0& o) : pfnParse(o.pfnParse), tArguments(o.tArguments) {}

    __forceinline Parse_1412256F0(void (*pfn)(int, void*, void*), int nConnection) : pfnParse(pfn), tArguments(nConnection) {}
    __forceinline Parse_1412256F0(void (*pfn)(int, void*, void*), const ParseArguments_1412256F0& tArguments_) : pfnParse(pfn), tArguments(tArguments_) {}
};
void sub_00000001412AF800(int nId, void* pData, void* pContext);   // 0x00000001412AF800

extern void* g_00000001417DD108[];   // 0x00000001417DD108
struct ParseCallable_1412256F0
{
    void** pVtbl;                           // 0x00
    Parse_1412256F0 tParse;                         // 0x08

    __forceinline ParseCallable_1412256F0(const Parse_1412256F0& tOther) : tParse(tOther) { pVtbl = g_00000001417DD108; }
};

inline void* AllocPayload_1412256F0(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct CopyInline_1412256F0 {};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

    // Copies the other callable in place.
    __forceinline Payload_1413832F0(const Payload_1413832F0& other, CopyInline_1412256F0)
    {
        nValue = 1;
        const IPayload_1412256F0* pObject = other.Get();
        if (pObject)
        {
            pObject->CopyTo(Reserve(pObject));
        }
    }
    // The place for an object: this slot when it fits, else a block on the heap.
    __forceinline void* Reserve(const IPayload_1412256F0* pObject)
    {
        PayloadInfo_1412256F0 tInfo;
        pObject->GetInfo(&tInfo);
        void* pWhere;
        if (tInfo.bInline && tInfo.nSize <= sizeof(Payload_1413832F0) && tInfo.nAlign <= 8)
            pWhere = this;
        else
        {
            void* pBlock = AllocPayload_1412256F0(tInfo.nSize);
            pWhere = pBlock;
            if (pBlock != this)
                nValue = (unsigned long long)pBlock | 1;
        }
        return pWhere;
    }
    __forceinline explicit Payload_1413832F0(const Parse_1412256F0& tParse);
    __forceinline explicit Payload_1413832F0(Payload_1413832F0* pMoved);
    __forceinline ~Payload_1413832F0()
    {
        IPayload_1412256F0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }

    IPayload_1412256F0* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_1412256F0*)(nValue & ~1ull) : (IPayload_1412256F0*)this; }
    void operator()(const RpcResult_1412256F0& tResult, const Response_1412256F0& tResponse) const { Get()->Invoke(tResult, tResponse); }
};
// The caller's callback behind the handler's own callable.
struct Record_14120A300
{
    const void* pVtbl;                      // 0x00
    Payload_1413832F0 tPayload;             // 0x08

    Record_14120A300(Slot_14008F8C0&& other);   // 0x000000014120A300
};
__forceinline Payload_1413832F0::Payload_1413832F0(const Parse_1412256F0& tParse)
{
    nValue = 1;
    new (this) ParseCallable_1412256F0(tParse);
}
__forceinline Payload_1413832F0::Payload_1413832F0(Payload_1413832F0* pMoved)
{
    Payload_1413832F0* const& p = pMoved;
    nValue = 1;
    if (p->Get())
    {
        void* pWhere = AllocPayload_1412256F0(sizeof(Record_14120A300));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Record_14120A300((Slot_14008F8C0&&)*p);
    }
}
__forceinline Payload_1413832F0 Wrap_1412256F0(Payload_1413832F0 tCallback) { return Payload_1413832F0(&tCallback); }

extern void* g_00000001417E10F0[];   // 0x00000001417E10F0
// Waits for the reply, parses it and hands it to the caller's callback.
struct ResponseHandler_1412256F0
{
    void** pVtbl;                           // 0x00
    Payload_1413832F0 tDone;                // 0x08
    Payload_1413832F0 tParse;               // 0x30

    __forceinline ResponseHandler_1412256F0(const Payload_1413832F0& tParse_, const Payload_1413832F0& tDone_)
        : pVtbl(g_00000001417E10F0), tDone(tDone_, CopyInline_1412256F0()), tParse(tParse_, CopyInline_1412256F0()) {}
    static void* operator new(size_t nSize) noexcept
    {
        void* pMemory = GetAllocator()->Allocate(nSize, 16);
        if (!pMemory)
            return nullptr;
        return pMemory;
    }
};

struct ResponseQueue_14120A9B0;
struct ResponseHandler_14120A9B0;
unsigned int sub_000000014114D710(ResponseQueue_14120A9B0*, ResponseHandler_14120A9B0*);   // 0x000000014114D710

struct IConnection_1412256F0
{
    virtual ResponseQueue_14120A9B0* GetResponses();
    virtual bool IsReady();
};
struct IMessage_1412256F0;

extern const char g_00000001417EA208[];   // 0x00000001417EA208
// iblis: differs it is a virtual function table, an array of function pointers
struct Message_14126D680;
void sub_000000014126D680(Message_14126D680* pThis);   // 0x000000014126D680
struct RepeatedField_1412256F0
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_1412256F0() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
};
// The header sent ahead of a request (a generated protobuf message).
struct Message_14126D680
{
    void** pVtbl;                           // 0x00
    void* pMetadata;                        // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char unk0x18[0x10];
    unsigned int nToken;                    // 0x28
    char unk0x2C[4];
    RepeatedField_1412256F0 tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_1412256F0 tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_1412256F0 tField78;               // 0x78
    RepeatedField_1412256F0 tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_14126D680() : pVtbl((void**)g_00000001417EA208), pMetadata(nullptr) { sub_000000014126D680(this); }
    ~Message_14126D680();   // 0x000000014126D6F0
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_0000000141164D00(Message_14126D680* pThis, const String_14120A9B0& sValue);   // 0x0000000141164D00

struct IRpcClient_1412256F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_1412256F0* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_14126D680* pHeader, const IMessage_1412256F0* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_1412256F0* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern char g_0000000141EBCA08[];   // 0x0000000141EBCA08
// iblis: differs the static-object constructors see it as bytes
extern char g_0000000141EBC6B0[];   // 0x0000000141EBC6B0
// iblis: differs the static-object constructors see it as bytes

// Calls method 1 of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x00000001412256F0
void sub_00000001412256F0(unsigned int nConnection, const IMessage_1412256F0* pRequest, const Payload_1413832F0& tCallback)
{
    const unsigned int& nTo = nConnection;
    IConnection_1412256F0* pConnection = g_0000000141EBC5B8.pSink->GetConnection(nTo);
    if (!pConnection)
    {
        tCallback(RpcResult_1412256F0(0xBD3), Response_1412256F0());
        return;
    }
    ResponseQueue_14120A9B0* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_1412256F0(0x76C), Response_1412256F0());
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_1412256F0(0xBCD), Response_1412256F0());
        return;
    }
    ResponseHandler_1412256F0* pHandler = new ResponseHandler_1412256F0(Payload_1413832F0(Parse_1412256F0(sub_00000001412AF800, nTo)), Wrap_1412256F0(tCallback));
    unsigned int nToken = sub_000000014114D710(pResponses, reinterpret_cast<ResponseHandler_14120A9B0*>(pHandler));
    Message_14126D680 tHeader;
    tHeader.SetToken(nToken);
    if (Compare_1412256F0((*(String_14120A9B0*)g_0000000141EBCA08), (*(String_14120A9B0*)g_0000000141EBC6B0)) != 0)
        sub_0000000141164D00(&tHeader, (*(String_14120A9B0*)g_0000000141EBCA08));
    g_0000000141EBC5B8.pSink->Send(0xECBE75BA, 1, nTo, &tHeader, pRequest);
}
