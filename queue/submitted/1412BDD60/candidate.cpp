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

struct Message_1412BDD60
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    ProtoString_1413B9650* pField0;
    ProtoString_1413B9650* pField2;
    long long nValue28;
    ProtoString_1413B9650* pField5;
    bool aFlags[2];

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412BDD60
void Message_1412BDD60::Clear()
{
    if (nHasBits & 0x7F)
    {
        auto* pDefault = g_0000000141DEAF58;
        memset(&nValue28, 0, sizeof(nValue28));
        memset(aFlags, 0, sizeof(aFlags));
        if (HasBit(0))
        {
            if (pField0 != pDefault)
                pField0->Clear();
        }
        if (HasBit(2))
        {
            if (pField2 != pDefault)
                pField2->Clear();
        }
        if (HasBit(5))
        {
            if (pField5 != pDefault)
                pField5->Clear();
        }
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
