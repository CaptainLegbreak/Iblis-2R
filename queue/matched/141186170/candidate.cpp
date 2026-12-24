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
    int Compare(const String_141186170& tOther) const
    {
        const unsigned long long nCount = tOther.nSize < nSize ? tOther.nSize : nSize;
        if (nCount)
        {
            const int nResult = memcmp(pData, tOther.pData, nCount);
            if (nResult)
                return nResult;
        }
        return (int)nSize - (int)tOther.nSize;
    }
};

// What a call ended with: an error code and a message.
struct RpcResult_141186170
{
    unsigned int nCode;                     // 0x00
    String_141186170 sMessage;                      // 0x08

    __forceinline explicit RpcResult_141186170(unsigned int nError) : nCode(nError) {}
};

struct IPayload_141186170
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const RpcResult_141186170& tResult);
};
// A callable: a function object stored in place, or a pointer to one on the heap when bit 0 is set.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0

    IPayload_141186170* Get() const { return (*(const unsigned char*)&nValue & 1) ? (IPayload_141186170*)(nValue & ~1ull) : (IPayload_141186170*)this; }
    void operator()(const RpcResult_141186170& tResult) const { Get()->Invoke(tResult); }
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
unsigned int sub_00000001410C90D0(ResponseQueue_141186170* pThis, ResponseHandler_141186170* pHandler);   // 0x00000001410C90D0

struct IConnection_141186170
{
    virtual ResponseQueue_141186170* GetResponses();
    virtual bool IsReady();
};
struct IMessage_141186170;

extern void* g_00000001416FCA28[];   // 0x00000001416FCA28
struct Message_1411E8CE0;
void sub_00000001411E8CE0(Message_1411E8CE0* pThis);   // 0x00000001411E8CE0
struct RepeatedField_141186170
{
    void** ppElements;                      // 0x00
    int nCurrent;                           // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    __forceinline RepeatedField_141186170() : ppElements(nullptr), nCurrent(0), nAllocated(0), nTotal(0) {}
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
    RepeatedField_141186170 tField30;               // 0x30
    char unk0x48[0x10];
    RepeatedField_141186170 tField58;               // 0x58
    char unk0x70[8];
    RepeatedField_141186170 tField78;               // 0x78
    RepeatedField_141186170 tField90;               // 0x90
    char unk0xA8[0x28];

    __forceinline Message_1411E8CE0() : pVtbl(g_00000001416FCA28), pMetadata(nullptr) { sub_00000001411E8CE0(this); }
    ~Message_1411E8CE0();   // 0x00000001411E8D50
    __forceinline void SetToken(unsigned int nValue) { aHasBits[0] |= 4; nToken = nValue; }
};
void sub_00000001410E0850(Message_1411E8CE0* pThis, const String_141186170& sValue);   // 0x00000001410E0850

struct IRpcClient_141186170
{
    virtual void Slot0();
    virtual void Slot1();
    virtual IConnection_141186170* GetConnection(unsigned int nConnection);
    virtual void Send(unsigned int nService, unsigned int nMethod, unsigned int nConnection, Message_1411E8CE0* pHeader, const IMessage_141186170* pRequest);
};
struct EventSinkHolder
{
    IRpcClient_141186170* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8
extern String_141186170 g_0000000141DCD568;   // 0x0000000141DCD568
extern String_141186170 g_0000000141DCD2E0;   // 0x0000000141DCD2E0

// Calls method 2 of the service: sends the request to nConnection and keeps the callback for the response. Without a
// ready connection the callback gets the error at once.
// 0x0000000141186170
void sub_0000000141186170(unsigned int nConnection, const IMessage_141186170* pRequest, const Payload_1412F4B00& tCallback)
{
    IConnection_141186170* pConnection = g_0000000141DCD1E8.pSink->GetConnection(nConnection);
    if (!pConnection)
    {
        tCallback(RpcResult_141186170(0xBD3));
        return;
    }
    ResponseQueue_141186170* pResponses = pConnection->GetResponses();
    if (!pResponses)
    {
        tCallback(RpcResult_141186170(0x76C));
        return;
    }
    if (!pConnection->IsReady())
    {
        tCallback(RpcResult_141186170(0xBCD));
        return;
    }
    unsigned int nToken = sub_00000001410C90D0(pResponses, new ResponseHandler_141186170(tCallback));
    Message_1411E8CE0 tHeader;
    tHeader.SetToken(nToken);
    if (g_0000000141DCD568.Compare(g_0000000141DCD2E0) != 0)
        sub_00000001410E0850(&tHeader, g_0000000141DCD568);
    g_0000000141DCD1E8.pSink->Send(0x1E688C05, 2, nConnection, &tHeader, pRequest);
}
