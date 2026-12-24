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
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs the definition takes the length as its own parameter type; it is a plain length here
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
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

struct Error_141285B00
{
    int nCode;                  // 0x00
    String_140035890 sDetail;   // 0x08

    __forceinline Error_141285B00(int nCode_) : nCode(nCode_) {}
    __forceinline Error_141285B00(const Error_141285B00& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

extern const char g_00000001417D4300[];   // 0x00000001417D4300
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
static DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
static IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator_141285B00()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    long long nSize;                    // 0x08
    long long nCapacity;                // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    static void operator delete(void* pMemory) { GetAllocator_141285B00()->Free(pMemory); }
};
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_141285B00
{
    void* pUnknown;

    __forceinline Metadata_141285B00() : pUnknown(0) {}
    __forceinline ~Metadata_141285B00() { sub_0000000140A7CCF0(&pUnknown); }
};

// the reply message: one string field
struct Response_141285B00
{
    const void* pVtbl;                  // 0x00
    Metadata_141285B00 tUnknown;        // 0x08
    unsigned int aHasBits[1];           // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pString18;   // 0x18

    __forceinline Response_141285B00() : pVtbl(g_00000001417D4300)
    {
        ::google::protobuf::internal::GetEmptyString();
        nCachedSize = 0;
        pString18 = g_0000000141DEAF58;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_141285B00()
    {
        pVtbl = g_00000001417D4300;
        if (pString18 != g_0000000141DEAF58)
            delete pString18;
    }
};

template <typename R, typename A, typename B>
struct Callable_141285B00
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_141285B00
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_141285B00<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_141285B00<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_141285B00
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_141285B00
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_141285B00* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_141285B00
{
    void* p00;
    Header_141285B00* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_141285B00
{
    void* pVtbl;                                                              // 0x00
    Function_141285B00<void, Error_141285B00, Response_141285B00> fnDone;     // 0x08
    Function_141285B00<bool, void*, Response_141285B00> fnParse;              // 0x30

    void sub_0000000141285B00(Packet_141285B00* pPacket);
};

// 0x0000000141285B00
void Handler_141285B00::sub_0000000141285B00(Packet_141285B00* pPacket)
{
    Response_141285B00 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_141285B00(0xBC0), tResponse);
        return;
    }
    Error_141285B00 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        sub_0000000140069E00(&tError.sDetail, pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
