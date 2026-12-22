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

struct Error_141230800
{
    int nCode;                  // 0x00
    String_140035890 sDetail;   // 0x08

    __forceinline Error_141230800(int nCode_) : nCode(nCode_) {}
    __forceinline Error_141230800(const Error_141230800& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

extern const char g_00000001417D00B0[];   // 0x00000001417D00B0
struct Metadata_141230800
{
    void* pUnknown;

    __forceinline Metadata_141230800() : pUnknown(0) {}
    __forceinline ~Metadata_141230800() { sub_0000000140A7CCF0(&pUnknown); }
};

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Repeated_141230800
{
    void** ppData;                  // 0x00
    int nSize;                      // 0x08
    int nAllocated;                 // 0x0C
    int nTotal;                     // 0x10

    __forceinline Repeated_141230800() : ppData(0), nSize(0), nAllocated(0), nTotal(0) {}
    __forceinline ~Repeated_141230800() { sub_0000000140724520((Array_140724520*)this); }
};

// the reply message: a repeated sub-message and a 64-bit field
struct Response_141230800
{
    const void* pVtbl;              // 0x00
    Metadata_141230800 tUnknown;    // 0x08
    unsigned int aHasBits[1];       // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                // 0x14
    Repeated_141230800 aItems;      // 0x18

    __forceinline Response_141230800()
    {
        pVtbl = g_00000001417D00B0;
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_141230800()
    {
        pVtbl = g_00000001417D00B0;
    }
};

template <typename R, typename A, typename B>
struct Callable_141230800
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_141230800
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_141230800<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_141230800<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_141230800
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_141230800
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_141230800* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_141230800
{
    void* p00;
    Header_141230800* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_141230800
{
    void* pVtbl;                                                              // 0x00
    Function_141230800<void, Error_141230800, Response_141230800> fnDone;     // 0x08
    Function_141230800<bool, void*, Response_141230800> fnParse;              // 0x30

    void sub_0000000141230800(Packet_141230800* pPacket);
};

// 0x0000000141230800
void Handler_141230800::sub_0000000141230800(Packet_141230800* pPacket)
{
    Response_141230800 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_141230800(0xBC0), tResponse);
        return;
    }
    Error_141230800 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        sub_0000000140069E00(&tError.sDetail, pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
