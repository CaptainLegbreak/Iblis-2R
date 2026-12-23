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
struct StringView_141232470
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_141232470(const String_14120A9B0& sOther) : pData(sOther.pData), nSize(sOther.nSize) {}
};
__forceinline int Compare_141232470(const StringView_141232470& sLeft, const String_14120A9B0& sRight)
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
struct RpcResult_141232470
{
    unsigned int nCode;                     // 0x00
    String_14120A9B0 sMessage;                      // 0x08

    __forceinline explicit RpcResult_141232470(unsigned int nError) : nCode(nError) {}
};

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Metadata_141232470
{
    void* pUnknown;                         // 0x00

    __forceinline Metadata_141232470() : pUnknown(0) {}
    __forceinline ~Metadata_141232470() { sub_0000000140A7CCF0(&pUnknown); }
};
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Repeated_141232470
{
    void** ppData;                          // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline Repeated_141232470() : ppData(0), nSize(0), nAllocated(0), nTotal(0) {}
    __forceinline ~Repeated_141232470() { sub_0000000140724520((Array_140724520*)this); }
};
extern const char g_00000001417D98F8[];   // 0x00000001417D98F8
// The reply (a generated protobuf message), empty when there is none.
struct Child_141232470 { virtual ~Child_141232470(); };
struct Message;
extern Message* default_instance_;   // 0x0000000141E0FCD0
struct Response_141232470
{
    const void* pVtbl;                      // 0x00
    Metadata_141232470 tUnknown;                    // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_141232470* pField18;                      // 0x18

    __forceinline Response_141232470() : pVtbl(g_00000001417D98F8)
    {
        nCachedSize = 0;
        pField18 = nullptr;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_141232470()
    {
        pVtbl = g_00000001417D98F8;
        if ((const void*)this != default_instance_)
        {
            delete pField18;
        }
    }
};

struct PayloadInfo_141232470
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bInline;                           // 0x10
};
struct IPayload_141232470
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_141232470& tResult, const Response_141232470& tResponse);
    virtual void GetInfo(PayloadInfo_141232470* pInfo) const;
    virtual void MoveTo(void* pWhere);
    virtual void CopyTo(void* pWhere) const;
};
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Slot_14008F8C0;

struct Connection_141232470;
// The parser of the reply: a function and the connection it is called with.
struct ParseArguments_141232470
{
    char cPlaceholder;
    int nConnection;                        // 0x04

    __forceinline explicit ParseArguments_141232470(int nConnection_) : nConnection(nConnection_) {}
};
struct Parse_141232470
{
    void (*pfnParse)(int nId, void* pData, void* pContext);
    ParseArguments_141232470 tArguments;            // 0x08

    __forceinline Parse_141232470(const Parse_141232470& o) : pfnParse(o.pfnParse), tArguments(o.tArguments) {}

    __forceinline Parse_141232470(void (*pfn)(int, void*, void*), int nConnection) : pfnParse(pfn), tArguments(nConnection) {}
    __forceinline Parse_141232470(void (*pfn)(int, void*, void*), const ParseArguments_141232470& tArguments_) : pfnParse(pfn), tArguments(tArguments_) {}
};
void sub_00000001412B21A0(int nId, void* pData, void* pContext);   // 0x00000001412B21A0

extern void* g_00000001417DFBE0[];   // 0x00000001417DFBE0
struct ParseCallable_141232470
{
    void** pVtbl;                           // 0x00
    Parse_141232470 tParse;                         // 0x08

    __forceinline ParseCallable_141232470(const Parse_141232470& tOther) : tParse(tOther) { pVtbl = g_00000001417DFBE0; }
};

inline void* AllocPayload_141232470(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct CopyInline_141232470 {};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

    // Copies the other callable in place.
    __forceinline Payload_1413832F0(const Payload_1413832F0& other, CopyInline_141232470)
    {
        nValue = 1;
        const IPayload_141232470* pObject = other.Get();
        if (pObject)
        {
            pObject->CopyTo(Reserve(pObject));
        }
    }
    // The place for an object: this slot when it fits, else a block on the heap.
    __forceinline void* Reserve(const IPayload_141232470* pObject)
    {
        PayloadInfo_141232470 tInfo;
        pObject->GetInfo(&tInfo);
        void* pWhere;
        if (tInfo.bInline && tInfo.nSize <= sizeof(Payload_1413832F0) && tInfo.nAlign <= 8)
            pWhere = this;
        else
        {
            void* pBlock = AllocPayload_141232470(tInfo.nSize);
            pWhere = pBlock;
            if (pBlock != this)
                nValue = (unsigned long long)pBlock | 1;
        }
        return pWhere;
    }
    __forceinline explicit Payload_1413832F0(const Parse_141232470& tParse);
    __forceinline explicit Payload_1413832F0(Payload_1413832F0* pMoved);
    __forceinline ~Payload_1413832F0()
    {
        IPayload_141232470* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }

    IPayload_141232470* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_141232470*)(nValue & ~1ull) : (IPayload_141232470*)this; }
    void operator()(const RpcResult_141232470& tResult, const Response_141232470& tResponse) const { Get()->Invoke(tResult, tResponse); }
};
// The caller's callback behind the handler's own callable.
struct Record_14120A300
{
    const void* pVtbl;                      // 0x00
    Payload_1413832F0 tPayload;             // 0x08

    Record_14120A300(Slot_14008F8C0&& other);   // 0x000000014120A300
};
__forceinline Payload_1413832F0::Payload_1413832F0(const Parse_141232470& tParse)
{
    nValue = 1;
    new (this) ParseCallable_141232470(tParse);
}
__forceinline Payload_1413832F0::Payload_1413832F0(Payload_1413832F0* pMoved)
{
    Payload_1413832F0* const& p = pMoved;
    nValue = 1;
    if (p->Get())
    {
        void* pWhere = AllocPayload_141232470(sizeof(Record_14120A300));
        if (pWhere != this)
            nValue = (unsigned long long)pWhere | 1;
        new (pWhere) Record_14120A300((Slot_14008F8C0&&)*p);
    }
}
__forceinline Payload_1413832F0 Wrap_141232470(Payload_1413832F0 tCallback) { return Payload_1413832F0(&tCallback); }

extern void* g_00000001417E2520[];   // 0x00000001417E2520
// Waits for the reply, parses it and hands it to the caller's callback.
struct ResponseHandler_141232470
{
    void** pVtbl;                           // 0x00
    Payload_1413832F0 tDone;                // 0x08
    Payload_1413832F0 tParse;               // 0x30

    __forceinline ResponseHandler_141232470(const Payload_1413832F0& tParse_, const Payload_1413832F0& tDone_)
        : pVtbl(g_00000001417E2520), tDone(tDone_, CopyInline_141232470()), tParse(tParse_, CopyInline_141232470()) {}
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

struct IConnection_141232470
{
    virtual ResponseQueue_14120A9B0* GetResponses();
    virtual bool IsReady();
};
struct IMessage_141232470;

extern const char g_00000001417EA208[];   // 0x00000001417EA208
// iblis: differs it is a virtual function table, an array of function pointers
struct Message_14126D680;
void sub_000000014126D680(Message_14126D680* pThis);   // 0x000000014126D680
struct RepeatedField_141232470
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_141232470() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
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
    RepeatedField_141232470 tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_141232470 tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_141232470 tField78;               // 0x78
    RepeatedField_141232470 tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_14126D680() : pVtbl((void**)g_00000001417EA208), pMetadata(nullptr) { sub_000000014126D680(this); }
    ~Message_14126D680();   // 0x000000014126D6F0
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_0000000141164D00(Message_14126D680* pThis, const String_14120A9B0& sValue);   // 0x0000000141164D00

struct IRpcClient_141232470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_141232470* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_14126D680* pHeader, const IMessage_141232470* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_141232470* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern char g_0000000141EBCB28[];   // 0x0000000141EBCB28
// iblis: differs the static-object constructors see it as bytes
extern char g_0000000141EBC6B0[];   // 0x0000000141EBC6B0
// iblis: differs the static-object constructors see it as bytes

// Calls method 10 of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x0000000141232470
void sub_0000000141232470(unsigned int nConnection, const IMessage_141232470* pRequest, const Payload_1413832F0& tCallback)
{
    const unsigned int& nTo = nConnection;
    IConnection_141232470* pConnection = g_0000000141EBC5B8.pSink->GetConnection(nTo);
    if (!pConnection)
    {
        tCallback(RpcResult_141232470(0xBD3), Response_141232470());
        return;
    }
    ResponseQueue_14120A9B0* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_141232470(0x76C), Response_141232470());
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_141232470(0xBCD), Response_141232470());
        return;
    }
    ResponseHandler_141232470* pHandler = new ResponseHandler_141232470(Payload_1413832F0(Parse_141232470(sub_00000001412B21A0, nTo)), Wrap_141232470(tCallback));
    unsigned int nToken = sub_000000014114D710(pResponses, reinterpret_cast<ResponseHandler_14120A9B0*>(pHandler));
    Message_14126D680 tHeader;
    tHeader.SetToken(nToken);
    if (Compare_141232470((*(String_14120A9B0*)g_0000000141EBCB28), (*(String_14120A9B0*)g_0000000141EBC6B0)) != 0)
        sub_0000000141164D00(&tHeader, (*(String_14120A9B0*)g_0000000141EBCB28));
    g_0000000141EBC5B8.pSink->Send(0x798D39D1, 10, nTo, &tHeader, pRequest);
}
