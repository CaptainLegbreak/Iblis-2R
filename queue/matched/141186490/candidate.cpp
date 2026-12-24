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

struct Error_141186490
{
    int nCode;                  // 0x00
    String_1400357E0 sDetail;   // 0x08

    __forceinline Error_141186490(int nCode_) : nCode(nCode_) {}
    __forceinline Error_141186490(const Error_141186490& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

extern const char g_00000001416E4AA8[];   // 0x00000001416E4AA8
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }

// the reply message: one string field
struct Response_141186490
{
    const void* pVtbl;                  // 0x00
    void* pUnknown;                     // 0x08
    unsigned int aHasBits[1];           // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                    // 0x14
    ProtoString_14132B2C0* pString18;   // 0x18
    int n20;                            // 0x20

    __forceinline Response_141186490() : pVtbl(g_00000001416E4AA8), pUnknown(0)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString18 = g_0000000141CFBD30;
        n20 = 0;
        aHasBits[0] = 0;
    }
    ~Response_141186490();   // 0x00000001411347E0
};

template <typename R, typename A, typename B>
struct Callable_141186490
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_141186490
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_141186490<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_141186490<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_141186490
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_141186490
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_141186490* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_141186490
{
    void* p00;
    Header_141186490* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_141186490
{
    void* pVtbl;                                                              // 0x00
    Function_141186490<void, Error_141186490, Response_141186490> fnDone;     // 0x08
    Function_141186490<bool, void*, Response_141186490> fnParse;              // 0x30

    void sub_0000000141186490(Packet_141186490* pPacket);
};

// 0x0000000141186490
void Handler_141186490::sub_0000000141186490(Packet_141186490* pPacket)
{
    Response_141186490 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_141186490(0xBC0), tResponse);
        return;
    }
    Error_141186490 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        ((String_1400357E0*)(&tError.sDetail))->assign(pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
