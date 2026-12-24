#include <string.h>
// A bgs-sdk response handler: parses the reply when the header reports success, then hands the error and the message
// to the caller's callback.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    __forceinline String_1400357E0(const String_1400357E0& tOther)
    {
        sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
    }
    __forceinline ~String_1400357E0()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

struct Error_1411A1B20
{
    int nCode;                  // 0x00
    String_1400357E0 sDetail;   // 0x08

    __forceinline Error_1411A1B20(int nCode_) : nCode(nCode_) {}
    __forceinline Error_1411A1B20(const Error_1411A1B20& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

extern void* g_00000001416F3CA0[];   // 0x00000001416F3CA0
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// the reply message: two string fields
struct sub_00000001411A2640
{
    const void* pVtbl;                  // 0x00
    void* pUnknown;                     // 0x08
    unsigned int aHasBits[1];           // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                    // 0x14
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    ProtoString_14132B2C0* pString20;   // 0x20
    ProtoString_14132B2C0* pString28;   // 0x28

    __forceinline sub_00000001411A2640() : pVtbl(g_00000001416F3CA0), pUnknown(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString20 = g_0000000141CFBD30;
        pString28 = g_0000000141CFBD30;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~sub_00000001411A2640();   // 0x00000001411A2640
};

template <typename R, typename A, typename B>
struct Callable_1411A1B20
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_1411A1B20
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_1411A1B20<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_1411A1B20<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_1411A1B20
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_1411A1B20
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_1411A1B20* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_1411A1B20
{
    void* p00;
    Header_1411A1B20* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_1411A1B20
{
    void* pVtbl;                                                              // 0x00
    Function_1411A1B20<void, Error_1411A1B20, sub_00000001411A2640> fnDone;     // 0x08
    Function_1411A1B20<bool, void*, sub_00000001411A2640> fnParse;              // 0x30

    void sub_00000001411A1B20(Packet_1411A1B20* pPacket);
};

// 0x00000001411A1B20
void Handler_1411A1B20::sub_00000001411A1B20(Packet_1411A1B20* pPacket)
{
    sub_00000001411A2640 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_1411A1B20(0xBC0), tResponse);
        return;
    }
    Error_1411A1B20 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        ((String_1400357E0*)(&tError.sDetail))->assign(pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
