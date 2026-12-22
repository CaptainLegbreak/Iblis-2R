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

struct Message_14123FC90
{
    void Clear();   // 0x000000014123FC90
};

struct Message_1412AC0B0
{
    void* pVtbl;                         // 0x00
    UnknownFieldSet tUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    long long n18;                       // 0x18
    Message_14123FC90* pSub;                          // 0x20

    void Clear();
};

// 0x00000001412AC0B0
void Message_1412AC0B0::Clear()
{
    if (aHasBits[0] & 3)
    {
        const bool bSub = (aHasBits[0] >> 1) & 1;
        n18 = 0;
        if (bSub && pSub)
            pSub->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
