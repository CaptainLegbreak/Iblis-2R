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
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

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

struct Error_1411C6DD0
{
    int nCode;                  // 0x00
    String_1400357E0 sDetail;   // 0x08

    __forceinline Error_1411C6DD0(int nCode_) : nCode(nCode_) {}
    __forceinline Error_1411C6DD0(const Error_1411C6DD0& tOther) : nCode(tOther.nCode), sDetail(tOther.sDetail) {}
};

extern void* g_00000001416F66A0[];   // 0x00000001416F66A0
struct Metadata_1411C6DD0
{
    void* pUnknown;

    __forceinline Metadata_1411C6DD0() : pUnknown(0) {}
    __forceinline ~Metadata_1411C6DD0() { sub_0000000140A02FE0(&pUnknown); }
};

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct Repeated_1411C6DD0
{
    void** ppData;                  // 0x00
    int nSize;                      // 0x08
    int nAllocated;                 // 0x0C
    int nTotal;                     // 0x10

    __forceinline Repeated_1411C6DD0() : ppData(0), nSize(0), nAllocated(0), nTotal(0) {}
    __forceinline ~Repeated_1411C6DD0() { sub_00000001406B4820((Array_1406B4820*)this); }
};

// the reply message: a repeated sub-message and a 64-bit field
struct Response_1411C6DD0
{
    const void* pVtbl;              // 0x00
    Metadata_1411C6DD0 tUnknown;    // 0x08
    unsigned int aHasBits[1];       // 0x10  an array, as protobuf declares it: it decides the stack order
    int nCachedSize;                // 0x14
    Repeated_1411C6DD0 aItems;      // 0x18
    unsigned long long nField2;     // 0x30

    __forceinline Response_1411C6DD0()
    {
        pVtbl = (const char*)g_00000001416F66A0;
        nCachedSize = 0;
        nField2 = 0;
        aHasBits[0] = 0;
    }
    __forceinline ~Response_1411C6DD0()
    {
        pVtbl = (const char*)g_00000001416F66A0;
    }
};

template <typename R, typename A, typename B>
struct Callable_1411C6DD0
{
    virtual void Destroy();
    virtual R Invoke(A* pFirst, B* pSecond);
};

template <typename R, typename A, typename B>
struct Function_1411C6DD0
{
    union
    {
        unsigned long long nTagged;
        unsigned char bOnHeap : 1;
        void* aStorage[5];
    };

    __forceinline Callable_1411C6DD0<R, A, B>* Get()
    {
        void* p = this;
        if (bOnHeap)
            p = (void*)(nTagged & ~1ull);
        return (Callable_1411C6DD0<R, A, B>*)p;
    }
    __forceinline R operator()(A tFirst, B& tSecond)
    {
        return Get()->Invoke(&tFirst, &tSecond);
    }
};

struct Text_1411C6DD0
{
    const char* pData;
    unsigned long long nSize;
};

struct Header_1411C6DD0
{
    char unk0x00[0x10];
    unsigned int aHasBits[1];       // 0x10
    char unk0x14[0x34];
    int nStatus;                    // 0x48
    char unk0x4C[0x74];
    Text_1411C6DD0* pDetail;        // 0xC0

    bool HasDetail() const { return (aHasBits[0] & 0x40000u) != 0; }
};

struct Packet_1411C6DD0
{
    void* p00;
    Header_1411C6DD0* pHeader;      // 0x08
    void* p10;
    void* pBody;                    // 0x18
};

struct Handler_1411C6DD0
{
    void* pVtbl;                                                              // 0x00
    Function_1411C6DD0<void, Error_1411C6DD0, Response_1411C6DD0> fnDone;     // 0x08
    Function_1411C6DD0<bool, void*, Response_1411C6DD0> fnParse;              // 0x30

    void sub_00000001411C6DD0(Packet_1411C6DD0* pPacket);
};

// 0x00000001411C6DD0
void Handler_1411C6DD0::sub_00000001411C6DD0(Packet_1411C6DD0* pPacket)
{
    Response_1411C6DD0 tResponse;
    if (pPacket->pHeader->nStatus == 0 && !fnParse(pPacket->pBody, tResponse))
    {
        fnDone(Error_1411C6DD0(0xBC0), tResponse);
        return;
    }
    Error_1411C6DD0 tError(pPacket->pHeader->nStatus);
    if (pPacket->pHeader->HasDetail())
        ((String_1400357E0*)(&tError.sDetail))->assign(pPacket->pHeader->pDetail->pData, pPacket->pHeader->pDetail->nSize);
    fnDone(tError, tResponse);
}
