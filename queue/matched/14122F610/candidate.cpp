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
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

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

struct Error_14122F610
{
    int nCode;                  // 0x00
    String_140035890 sDetail;   // 0x08

    __forceinline Error_14122F610(int nCode_) : nCode(nCode_) {}
    __forceinline Error_14122F610(const Error_14122F610& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

struct Deletable_14122F610
{
    virtual ~Deletable_14122F610();
};

extern const char g_00000001417E2058[];   // 0x00000001417E2058
class Deletable_000000014122BDE0;
extern Deletable_000000014122BDE0* SubscribeResponse_default_instance_;   // 0x0000000141E0FFE0

// the reply message: one optional sub-message
struct Response_14122F610
{
    const void* pVtbl;              // 0x00
    void* pUnknown;                 // 0x08
    unsigned int aHasBits[1];       // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                // 0x14
    Deletable_14122F610* pField1;   // 0x18

    __forceinline Response_14122F610()
    {
        pVtbl = g_00000001417E2058;
        pUnknown = 0;
        nCachedSize = 0;
        pField1 = 0;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_14122F610()
    {
        pVtbl = g_00000001417E2058;
        if (this != (Response_14122F610*)SubscribeResponse_default_instance_)
            delete pField1;
        sub_0000000140A7CCF0(&pUnknown);
    }
};

template <typename R, typename A, typename B>
struct Callable_14122F610
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_14122F610
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_14122F610<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_14122F610<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_14122F610
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_14122F610
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_14122F610* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_14122F610
{
    void* p00;
    Header_14122F610* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_14122F610
{
    void* pVtbl;                                                              // 0x00
    Function_14122F610<void, Error_14122F610, Response_14122F610> fnDone;     // 0x08
    Function_14122F610<bool, void*, Response_14122F610> fnParse;              // 0x30

    void sub_000000014122F610(Packet_14122F610* pPacket);
};

// 0x000000014122F610
void Handler_14122F610::sub_000000014122F610(Packet_14122F610* pPacket)
{
    Response_14122F610 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_14122F610(0xBC0), tResponse);
        return;
    }
    Error_14122F610 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        sub_0000000140069E00(&tError.sDetail, pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
