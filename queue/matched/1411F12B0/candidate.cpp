extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct LogMessage
{
    LogMessage(int nLevel, const char* szFile, int nLine);
    ~LogMessage();
    LogMessage& operator<<(const char* szText);
    char aData[0x30];
};

struct LogFinisher
{
    void operator=(LogMessage& tMessage);
};

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries keep rcx's home slot.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct UnknownField
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields
{
    UnknownField* pData;        // 0x00
    unsigned long long nSize;   // 0x08
};

struct UnknownFieldSet
{
    UnknownFields* pFields;

    void ClearFallback()
    {
        GOOGLE_DCHECK(pFields != 0);
        for (int i = 0; i < pFields->nSize; i++)
            pFields->pData[i].Delete();
        pFields->nSize = 0;
    }

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct Message_140752410;
struct Message_140752410 {
    static void Clear(Message_140752410* pThis); // 0x0000000140752410
};
// Message_140752410::Clear declaration moved to stub struct above

struct Message_14119CD90;
struct Message_14119CD90 {
    static void Clear(Message_14119CD90* pThis); // 0x000000014119CD90
};
// Message_14119CD90::Clear declaration moved to stub struct above

struct Message_14119E720;
void sub_000000014119E720(Message_14119E720* pThis);   // 0x000000014119E720
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_1411F12B0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    Message_140752410* pField18;
    Message_140752410* pField20;
    Message_14119CD90* pField28;
    Message_14119E720* pField30;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411F12B0
void Message_1411F12B0::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pField18)
            Message_140752410::Clear(pField18);
        if (HasBit(1) && pField20)
            Message_140752410::Clear(pField20);
        if (HasBit(2) && pField28)
            Message_14119CD90::Clear(pField28);
        if (HasBit(3) && pField30)
            sub_000000014119E720(pField30);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
