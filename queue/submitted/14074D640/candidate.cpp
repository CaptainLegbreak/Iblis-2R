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

struct Message_14074D640
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    int aValues18[6];
    int aValues30[3];
    bool aFlags3C[2];
    bool bFlag3E;
    bool bFlag3F;
    int aValues40[4];
    int aValues50[7];
    int aValues6C[4];

    void Clear();
};

// 0x000000014074D640
void Message_14074D640::Clear()
{
    if (nHasBits & 0xFF)
    {
        memset(aValues18, 0, sizeof(aValues18));
        memset(aFlags3C, 0, sizeof(aFlags3C));
    }
    if (nHasBits & 0xFF00)
    {
        memset(aValues30, 0, sizeof(aValues30));
        memset(aValues40, 0, sizeof(aValues40));
        bFlag3E = false;
    }
    if (nHasBits & 0xFF0000)
    {
        memset(aValues50, 0, sizeof(aValues50));
        bFlag3F = false;
    }
    memset(aValues6C, 0, sizeof(aValues6C));
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
