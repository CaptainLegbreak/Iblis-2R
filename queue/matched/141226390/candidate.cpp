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

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    __forceinline String_140035890(const String_140035890& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    __forceinline ~String_140035890()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

struct Error_141226390
{
    int nCode;                  // 0x00
    String_140035890 sDetail;   // 0x08

    __forceinline Error_141226390(int nCode_) : nCode(nCode_) {}
    __forceinline Error_141226390(const Error_141226390& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

extern void* g_00000001417E1380[];   // 0x00000001417E1380
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// the reply message: two string fields
struct sub_0000000141226EB0
{
    const void* pVtbl;                  // 0x00
    void* pUnknown;                     // 0x08
    unsigned int aHasBits[1];           // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                    // 0x14
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    ProtoString_1413B9650* pString20;   // 0x20
    ProtoString_1413B9650* pString28;   // 0x28

    __forceinline sub_0000000141226EB0() : pVtbl(g_00000001417E1380), pUnknown(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString20 = g_0000000141DEAF58;
        pString28 = g_0000000141DEAF58;
        n18 = 0;
        n1C = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~sub_0000000141226EB0();   // 0x0000000141226EB0
};

template <typename R, typename A, typename B>
struct Callable_141226390
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_141226390
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_141226390<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_141226390<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_141226390
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_141226390
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_141226390* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_141226390
{
    void* p00;
    Header_141226390* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_141226390
{
    void* pVtbl;                                                              // 0x00
    Function_141226390<void, Error_141226390, sub_0000000141226EB0> fnDone;     // 0x08
    Function_141226390<bool, void*, sub_0000000141226EB0> fnParse;              // 0x30

    void sub_0000000141226390(Packet_141226390* pPacket);
};

// 0x0000000141226390
void Handler_141226390::sub_0000000141226390(Packet_141226390* pPacket)
{
    sub_0000000141226EB0 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_141226390(0xBC0), tResponse);
        return;
    }
    Error_141226390 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        ((String_140035890*)(&tError.sDetail))->assign(pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
