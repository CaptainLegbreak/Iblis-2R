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

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1411775B0;
void sub_00000001411775B0(Message_1411775B0* pMessage);   // 0x00000001411775B0

struct Message_1411C1190
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    Message_1411775B0* pSub;
    ProtoString_1413B9650* pName;
    unsigned long long nFirst;
    unsigned long long nSecond;
    int nLast;

    static bool HasBit(unsigned int nBits, int nBit)
    {
        return (nBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411C1190
void Message_1411C1190::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        memset(&nFirst, 0, (char*)&nLast - (char*)&nFirst + sizeof(nLast));
        if (HasBit(aHasBits[0], 0) && pSub)
            sub_00000001411775B0(pSub);
        if (HasBit(aHasBits[0], 1) && pName != g_0000000141DEAF58)
            pName->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
