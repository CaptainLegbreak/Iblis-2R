// 0x000000014124B3B0  handles a service response: on success hands its payload to the parse callback, then reports a
// status (the response's error, or 3008 when nothing parsed it) to the completion callback

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern const char g_00000001417E4400[];   // 0x00000001417E4400

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_14124B3B0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_14124B3B0() : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
    String_14124B3B0(const String_14124B3B0& tOther)
    {
        sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
    }
    ~String_14124B3B0()
    {
        if ((long long)nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// An error code and its message.
struct Status_14124B3B0
{
    int nCode;
    String_14124B3B0 tMessage;

    explicit Status_14124B3B0(int nStatus) : nCode(nStatus) {}
};

struct ProtoString_14124B3B0
{
    const char* pData;
    unsigned long long nSize;
};

// The response's header: its error code and, when bit 18 is set, its error text.
struct Header_14124B3B0
{
    unsigned char pad00[0x10];
    unsigned int nHasBits;              // 0x10
    unsigned char pad14[0x34];
    int nError;                         // 0x48
    unsigned char pad4C[0x74];
    ProtoString_14124B3B0* pErrorText;  // 0xC0
};

struct Response_14124B3B0
{
    void* p00;
    Header_14124B3B0* pHeader;          // 0x08
    void* p10;
    void* pPayload;                     // 0x18
};

// The message the payload is parsed into (vtable 0x1417E4400).
struct Message_14124B3B0
{
    const void* pVtbl;                  // 0x00
    unsigned long long tMetadata;       // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    unsigned long long aRepeated[2];    // 0x18
    int nRepeatedTotal;                 // 0x28
    unsigned long long n30;             // 0x30

    Message_14124B3B0() : pVtbl(g_00000001417E4400), tMetadata(0)
    {
        aRepeated[0] = 0;
        aRepeated[1] = 0;
        nRepeatedTotal = 0;
        _has_bits_[0] = 0;
        _cached_size_ = 0;
        n30 = 0;
    }
    ~Message_14124B3B0()
    {
        pVtbl = g_00000001417E4400;
        sub_0000000140724520((Array_140724520*)aRepeated);
        sub_0000000140A7CCF0(&tMetadata);
    }
};

struct IParse_14124B3B0
{
    virtual void Slot0();
    virtual bool Call(void* const& pPayload, Message_14124B3B0& tMessage);
};

struct IDone_14124B3B0
{
    virtual void Slot0();
    virtual void Call(const Status_14124B3B0& tStatus, Message_14124B3B0& tMessage);
};

// A callback held by a pointer whose low bit marks it as set.
template <class T>
struct Callback_14124B3B0
{
    union
    {
        unsigned long long nValue;
        struct
        {
            unsigned long long bSet : 1;
        };
    };

    // non-original: a byte read, as the set bit is tested in memory before the pointer is loaded
    bool IsSet() const { return (*(const volatile unsigned char*)this & 1) != 0; }
    T* Get() const { return (T*)(nValue & ~1ull); }
};

struct Handler_14124B3B0
{
    void* pVtbl;                                // 0x00
    Callback_14124B3B0<IDone_14124B3B0> tDone;   // 0x08
    unsigned char pad10[0x20];
    Callback_14124B3B0<IParse_14124B3B0> tParse; // 0x30
};

// 0x000000014124B3B0
void sub_000000014124B3B0(Handler_14124B3B0* pThis, const Response_14124B3B0* pResponse)
{
    Message_14124B3B0 tMessage;
    if (pResponse->pHeader->nError == 0)
    {
        void* pPayload = pResponse->pPayload;
        if (!(pThis->tParse.IsSet()) || !pThis->tParse.Get()->Call(pPayload, tMessage))
        {
            Status_14124B3B0 tStatus(3008);
            if (pThis->tDone.IsSet())
                pThis->tDone.Get()->Call(tStatus, tMessage);
            return;
        }
    }
    Header_14124B3B0* pHeader = pResponse->pHeader;
    Status_14124B3B0 tError(pHeader->nError);
    if ((pHeader->nHasBits >> 18) & 1)
        sub_0000000140069E00(&tError.tMessage, pHeader->pErrorText->pData, pHeader->pErrorText->nSize);
    Status_14124B3B0 tStatus(tError);
    if (pThis->tDone.IsSet())
        pThis->tDone.Get()->Call(tStatus, tMessage);
}
