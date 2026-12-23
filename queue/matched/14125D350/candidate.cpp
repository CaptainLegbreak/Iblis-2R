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
struct StringView_14125D350
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_14125D350(const String_14120A9B0& sOther) : pData(sOther.pData), nSize(sOther.nSize) {}
};
__forceinline int Compare_14125D350(const StringView_14125D350& sLeft, const String_14120A9B0& sRight)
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
struct RpcResult_14125D350
{
    unsigned int nCode;                     // 0x00
    String_14120A9B0 sMessage;                      // 0x08

    __forceinline explicit RpcResult_14125D350(unsigned int nError) : nCode(nError) {}
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Metadata_14125D350
{
    void* pUnknown;                         // 0x00

    __forceinline Metadata_14125D350() : pUnknown(0) {}
    __forceinline ~Metadata_14125D350() { sub_0000000140A7CCF0(&pUnknown); }
};
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Repeated_14125D350
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline Repeated_14125D350() : ppData(0), nSize(0), nAllocated(0), nTotal(0) {}
    __forceinline ~Repeated_14125D350() { sub_0000000140724520((Array_140724520*)this); }
};
extern void* g_00000001417E7A58[];   // 0x00000001417E7A58
// The reply (a generated protobuf message), empty when there is none.
struct Response_14125D350
{
    const void* pVtbl;                      // 0x00
    Metadata_14125D350 tUnknown;                    // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Repeated_14125D350 aItems;                      // 0x18

    __forceinline Response_14125D350() : pVtbl((const char*)g_00000001417E7A58)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_14125D350() { pVtbl = (const char*)g_00000001417E7A58; }
};

struct PayloadInfo_14125D350
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};
struct IPayload_14125D350
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_14125D350& tResult, const Response_14125D350& tResponse);
    virtual void GetInfo(PayloadInfo_14125D350* pInfo) const;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) const;
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_14008F8C0;

struct Connection_14125D350;
// The parser of the reply: a function and the connection it is called with.
struct ParseArguments_14125D350
{
    char cPlaceholder;
    int nConnection;                        // 0x04

    __forceinline explicit ParseArguments_14125D350(int nConnection_) : nConnection(nConnection_) {}
};
struct Parse_14125D350
{
    void (*pfnParse)(int nId, void* pData, void* pContext);
    ParseArguments_14125D350 tArguments;            // 0x08

    __forceinline Parse_14125D350(const Parse_14125D350& o) : pfnParse(o.pfnParse), tArguments(o.tArguments) {}

    __forceinline Parse_14125D350(void (*pfn)(int, void*, void*), int nConnection) : pfnParse(pfn), tArguments(nConnection) {}
    __forceinline Parse_14125D350(void (*pfn)(int, void*, void*), const ParseArguments_14125D350& tArguments_) : pfnParse(pfn), tArguments(tArguments_) {}
};
void sub_00000001412B7AC0(int nId, void* pData, void* pContext);   // 0x00000001412B7AC0

extern void* g_00000001417DFBE0[];   // 0x00000001417DFBE0
struct ParseCallable_14125D350
{
    void** pVtbl;                           // 0x00
    Parse_14125D350 tParse;                         // 0x08

    __forceinline ParseCallable_14125D350(const Parse_14125D350& tOther) : tParse(tOther) { pVtbl = g_00000001417DFBE0; }
};

inline void* AllocPayload_14125D350(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct CopyInline_14125D350 {};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

    // Copies the other callable in place.
    __forceinline Payload_1413832F0(const Payload_1413832F0& other, CopyInline_14125D350)
    {
        nValue = 1;
        const IPayload_14125D350* pObject = other.Get();
        if (pObject)
        {
            pObject->CopyTo(Reserve(pObject));
        }
    }
    // The place for an object: this slot when it fits, else a block on the heap.
    __forceinline void* Reserve(const IPayload_14125D350* pObject)
    {
        PayloadInfo_14125D350 tInfo;
        pObject->GetInfo(&tInfo);
        void* pWhere;
        if (tInfo.bInline && tInfo.nSize <= sizeof(Payload_1413832F0) && tInfo.nAlign <= 8)
            pWhere = this;
        else
        {
            void* pBlock = AllocPayload_14125D350(tInfo.nSize);
            pWhere = pBlock;
            if (pBlock != this)
                nValue = (unsigned long long)pBlock | 1;
        }
        return pWhere;
    }
    __forceinline explicit Payload_1413832F0(const Parse_14125D350& tParse);
    __forceinline explicit Payload_1413832F0(Payload_1413832F0* pMoved);
    __forceinline ~Payload_1413832F0()
    {
        IPayload_14125D350* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }

    IPayload_14125D350* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_14125D350*)(nValue & ~1ull) : (IPayload_14125D350*)this; }
    void operator()(const RpcResult_14125D350& tResult, const Response_14125D350& tResponse) const { Get()->Invoke(tResult, tResponse); }
};
// The caller's callback behind the handler's own callable.
struct Record_14120A300
{
    const void* pVtbl;                      // 0x00
    Payload_1413832F0 tPayload;             // 0x08

    Record_14120A300(Slot_14008F8C0&& other);   // 0x000000014120A300
};
__forceinline Payload_1413832F0::Payload_1413832F0(const Parse_14125D350& tParse)
{
    nValue = 1;
    new (this) ParseCallable_14125D350(tParse);
}
__forceinline Payload_1413832F0::Payload_1413832F0(Payload_1413832F0* pMoved)
{
    Payload_1413832F0* const& p = pMoved;
    nValue = 1;
    if (p->Get())
    {
        void* pWhere = AllocPayload_14125D350(sizeof(Record_14120A300));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Record_14120A300((Slot_14008F8C0&&)*p);
    }
}
__forceinline Payload_1413832F0 Wrap_14125D350(Payload_1413832F0 tCallback) { return Payload_1413832F0(&tCallback); }

extern void* g_00000001417E7FB0[];   // 0x00000001417E7FB0
// Waits for the reply, parses it and hands it to the caller's callback.
struct ResponseHandler_14125D350
{
    void** pVtbl;                           // 0x00
    Payload_1413832F0 tDone;                // 0x08
    Payload_1413832F0 tParse;               // 0x30

    __forceinline ResponseHandler_14125D350(const Payload_1413832F0& tParse_, const Payload_1413832F0& tDone_)
        : pVtbl(g_00000001417E7FB0), tDone(tDone_, CopyInline_14125D350()), tParse(tParse_, CopyInline_14125D350()) {}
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

struct IConnection_14125D350
{
    virtual ResponseQueue_14120A9B0* GetResponses();
    virtual bool IsReady();
};
struct IMessage_14125D350;

extern const char g_00000001417EA208[];   // 0x00000001417EA208
// iblis: differs it is a virtual function table, an array of function pointers
struct Message_14126D680;
void sub_000000014126D680(Message_14126D680* pThis);   // 0x000000014126D680
struct RepeatedField_14125D350
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_14125D350() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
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
    RepeatedField_14125D350 tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_14125D350 tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_14125D350 tField78;               // 0x78
    RepeatedField_14125D350 tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_14126D680() : pVtbl((void**)g_00000001417EA208), pMetadata(nullptr) { sub_000000014126D680(this); }
    ~Message_14126D680();   // 0x000000014126D6F0
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_0000000141164D00(Message_14126D680* pThis, const String_14120A9B0& sValue);   // 0x0000000141164D00

struct IRpcClient_14125D350
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_14125D350* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_14126D680* pHeader, const IMessage_14125D350* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_14125D350* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern char g_0000000141EBC6B0[];   // 0x0000000141EBC6B0
// iblis: differs the static-object constructors see it as bytes

// Calls method 1 of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x000000014125D350
void sub_000000014125D350(unsigned int nConnection, const String_14120A9B0& sTarget, const IMessage_14125D350* pRequest, const Payload_1413832F0& tCallback)
{
    const unsigned int& nTo = nConnection;
    IConnection_14125D350* pConnection = g_0000000141EBC5B8.pSink->GetConnection(nTo);
    if (!pConnection)
    {
        tCallback(RpcResult_14125D350(0xBD3), Response_14125D350());
        return;
    }
    ResponseQueue_14120A9B0* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_14125D350(0x76C), Response_14125D350());
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_14125D350(0xBCD), Response_14125D350());
        return;
    }
    ResponseHandler_14125D350* pHandler = new ResponseHandler_14125D350(Payload_1413832F0(Parse_14125D350(sub_00000001412B7AC0, nTo)), Wrap_14125D350(tCallback));
    unsigned int nToken = sub_000000014114D710(pResponses, reinterpret_cast<ResponseHandler_14120A9B0*>(pHandler));
    Message_14126D680 tHeader;
    tHeader.SetToken(nToken);
    if (Compare_14125D350(sTarget, (*(String_14120A9B0*)g_0000000141EBC6B0)) != 0)
        sub_0000000141164D00(&tHeader, sTarget);
    g_0000000141EBC5B8.pSink->Send(0xC12828F9, 1, nTo, &tHeader, pRequest);
}
