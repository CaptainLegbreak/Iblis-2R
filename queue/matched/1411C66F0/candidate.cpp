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
struct StringView_1411C66F0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline StringView_1411C66F0(const String_141186170& sOther) : pData(sOther.pData), nSize(sOther.nSize) {}
};
__forceinline int Compare_1411C66F0(const StringView_1411C66F0& sLeft, const String_141186170& sRight)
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
struct RpcResult_1411C66F0
{
    unsigned int nCode;                     // 0x00
    String_141186170 sMessage;                      // 0x08

    __forceinline explicit RpcResult_1411C66F0(unsigned int nError) : nCode(nError) {}
};

struct IPayload_1411C66F0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_1411C66F0& tResult);
};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0

    IPayload_1411C66F0* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_1411C66F0*)(nValue & ~1ull) : (IPayload_1411C66F0*)this; }
    void operator()(const RpcResult_1411C66F0& tResult) const { Get()->Invoke(tResult); }
};

extern void* g_00000001416EFAD0[];   // 0x00000001416EFAD0
// Waits for the response and hands it to the caller's callback.
struct ResponseHandler_141186170
{
    void** pVtbl;                           // 0x00
    Payload_1412F4B00 tCallback;            // 0x08

    __forceinline ResponseHandler_141186170(const Payload_1412F4B00& tOther) : pVtbl(g_00000001416EFAD0), tCallback(tOther) {}
    static void* operator new(size_t nSize) noexcept { return GetAllocator()->Allocate(nSize, 16); }
};

struct ResponseQueue_141186170;
unsigned int sub_00000001410C90D0(ResponseQueue_141186170*, ResponseHandler_141186170*);   // 0x00000001410C90D0

struct IConnection_1411C66F0
{
    virtual ResponseQueue_141186170* GetResponses();
    virtual bool IsReady();
};
struct IMessage_1411C66F0;

extern void* g_00000001416FCA28[];   // 0x00000001416FCA28
struct Message_1411E8CE0;
void sub_00000001411E8CE0(Message_1411E8CE0* pThis);   // 0x00000001411E8CE0
struct RepeatedField_1411C66F0
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_1411C66F0() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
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
    RepeatedField_1411C66F0 tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_1411C66F0 tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_1411C66F0 tField78;               // 0x78
    RepeatedField_1411C66F0 tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_1411E8CE0() : pVtbl(g_00000001416FCA28), pMetadata(nullptr) { sub_00000001411E8CE0(this); }
    ~Message_1411E8CE0();   // 0x00000001411E8D50
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_00000001410E0850(Message_1411E8CE0* pThis, const String_141186170& sValue);   // 0x00000001410E0850

struct IRpcClient_1411C66F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_1411C66F0* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_1411E8CE0* pHeader, const IMessage_1411C66F0* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_1411C66F0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern String_141186170 g_0000000141DCD2E0;   // 0x0000000141DCD2E0

// Calls method 13 of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x00000001411C66F0
void sub_00000001411C66F0(unsigned int nConnection, const String_141186170& sTarget, const IMessage_1411C66F0* pRequest, const Payload_1412F4B00& tCallback)
{
    IConnection_1411C66F0* pConnection = g_0000000141DCD1E8.pSink->GetConnection(nConnection);
    if (!pConnection)
    {
        tCallback(RpcResult_1411C66F0(0xBD3));
        return;
    }
    ResponseQueue_141186170* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_1411C66F0(0x76C));
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_1411C66F0(0xBCD));
        return;
    }
    unsigned int nToken = sub_00000001410C90D0(pResponses, new ResponseHandler_141186170(tCallback));
    Message_1411E8CE0 tHeader;
    tHeader.SetToken(nToken);
    if (Compare_1411C66F0(sTarget, g_0000000141DCD2E0) != 0)
        sub_00000001410E0850(&tHeader, sTarget);
    g_0000000141DCD1E8.pSink->Send(0x5869BE8C, 13, nConnection, &tHeader, pRequest);
}
