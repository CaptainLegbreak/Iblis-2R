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
struct StringView_14124B090
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_14124B090(const String_14120A9B0& sOther) : pData(sOther.pData), nSize(sOther.nSize) {}
};
__forceinline int Compare_14124B090(const StringView_14124B090& sLeft, const String_14120A9B0& sRight)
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
struct RpcResult_14124B090
{
    unsigned int nCode;                     // 0x00
    String_14120A9B0 sMessage;                      // 0x08

    __forceinline explicit RpcResult_14124B090(unsigned int nError) : nCode(nError) {}
};

struct IPayload_14124B090
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_14124B090& tResult);
};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0

    IPayload_14124B090* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_14124B090*)(nValue & ~1ull) : (IPayload_14124B090*)this; }
    void operator()(const RpcResult_14124B090& tResult) const { Get()->Invoke(tResult); }
};

extern void* g_00000001417DD0C8[];   // 0x00000001417DD0C8
// iblis: differs it is a virtual function table, an array of function pointers
// Waits for the response and hands it to the caller's callback.
struct ResponseHandler_14120A9B0
{
    void** pVtbl;                           // 0x00
    Payload_1413832F0 tCallback;            // 0x08

    __forceinline ResponseHandler_14120A9B0(const Payload_1413832F0& tOther) : pVtbl(g_00000001417DD0C8), tCallback(tOther) {}
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct ResponseQueue_14120A9B0;
unsigned int sub_000000014114D710(ResponseQueue_14120A9B0*, ResponseHandler_14120A9B0*);   // 0x000000014114D710

struct IConnection_14124B090
{
    virtual ResponseQueue_14120A9B0* GetResponses();
    virtual bool IsReady();
};
struct IMessage_14124B090;

extern const char g_00000001417EA208[];   // 0x00000001417EA208
// iblis: differs it is a virtual function table, an array of function pointers
struct Message_14126D680;
void sub_000000014126D680(Message_14126D680* pThis);   // 0x000000014126D680
struct RepeatedField_14124B090
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_14124B090() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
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
    RepeatedField_14124B090 tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_14124B090 tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_14124B090 tField78;               // 0x78
    RepeatedField_14124B090 tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_14126D680() : pVtbl((void**)g_00000001417EA208), pMetadata(nullptr) { sub_000000014126D680(this); }
    ~Message_14126D680();   // 0x000000014126D6F0
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_0000000141164D00(Message_14126D680* pThis, const String_14120A9B0& sValue);   // 0x0000000141164D00

struct IRpcClient_14124B090
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_14124B090* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_14126D680* pHeader, const IMessage_14124B090* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_14124B090* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8
extern char g_0000000141EBC6B0[];   // 0x0000000141EBC6B0
// iblis: differs the static-object constructors see it as bytes

// Calls method 13 of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x000000014124B090
void sub_000000014124B090(unsigned int nConnection, const String_14120A9B0& sTarget, const IMessage_14124B090* pRequest, const Payload_1413832F0& tCallback)
{
    IConnection_14124B090* pConnection = g_0000000141EBC5B8.pSink->GetConnection(nConnection);
    if (!pConnection)
    {
        tCallback(RpcResult_14124B090(0xBD3));
        return;
    }
    ResponseQueue_14120A9B0* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_14124B090(0x76C));
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_14124B090(0xBCD));
        return;
    }
    unsigned int nToken = sub_000000014114D710(pResponses, new ResponseHandler_14120A9B0(tCallback));
    Message_14126D680 tHeader;
    tHeader.SetToken(nToken);
    if (Compare_14124B090(sTarget, (*(String_14120A9B0*)g_0000000141EBC6B0)) != 0)
        sub_0000000141164D00(&tHeader, sTarget);
    g_0000000141EBC5B8.pSink->Send(0x5869BE8C, 13, nConnection, &tHeader, pRequest);
}
