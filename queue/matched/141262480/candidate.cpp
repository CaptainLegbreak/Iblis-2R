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

struct Error_141262480
{
    int nCode;                  // 0x00
    String_140035890 sDetail;   // 0x08

    __forceinline Error_141262480(int nCode_) : nCode(nCode_) {}
    __forceinline Error_141262480(const Error_141262480& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

struct Deletable_141262480
{
    virtual ~Deletable_141262480();
};

extern const char g_00000001417E8828[];   // 0x00000001417E8828
class Deletable_000000014125F150;
extern Deletable_000000014125F150* SubscribeResponse_default_instance_;   // 0x0000000141E101C0

// the reply message: one optional sub-message
struct Response_141262480
{
    const void* pVtbl;              // 0x00
    void* pUnknown;                 // 0x08
    unsigned int aHasBits[1];       // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                // 0x14
    Deletable_141262480* pField1;   // 0x18

    __forceinline Response_141262480()
    {
        pVtbl = g_00000001417E8828;
        pUnknown = 0;
        nCachedSize = 0;
        pField1 = 0;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_141262480()
    {
        pVtbl = g_00000001417E8828;
        if (this != (Response_141262480*)SubscribeResponse_default_instance_)
            delete pField1;
        sub_0000000140A7CCF0(&pUnknown);
    }
};

template <typename R, typename A, typename B>
struct Callable_141262480
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_141262480
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_141262480<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_141262480<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_141262480
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_141262480
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_141262480* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_141262480
{
    void* p00;
    Header_141262480* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_141262480
{
    void* pVtbl;                                                              // 0x00
    Function_141262480<void, Error_141262480, Response_141262480> fnDone;     // 0x08
    Function_141262480<bool, void*, Response_141262480> fnParse;              // 0x30

    void sub_0000000141262480(Packet_141262480* pPacket);
};

// 0x0000000141262480
void Handler_141262480::sub_0000000141262480(Packet_141262480* pPacket)
{
    Response_141262480 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_141262480(0xBC0), tResponse);
        return;
    }
    Error_141262480 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        sub_0000000140069E00(&tError.sDetail, pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
