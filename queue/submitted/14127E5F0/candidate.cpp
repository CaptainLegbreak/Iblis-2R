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

struct Message_14123FC90
{
    void Clear();   // 0x000000014123FC90
};

struct Message_14127E5F0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    unsigned long long nValue18;
    Message_14123FC90* pValue20;
    ProtoString_1413B9650* pName;
    int nValue30;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014127E5F0
void Message_14127E5F0::Clear()
{
    if (aHasBits[0] & 15)
    {
        nValue18 = 0;
        if (HasBit(1) && pValue20)
            pValue20->Clear();
        if (HasBit(2) && pName != g_0000000141DEAF58)
            pName->Clear();
        nValue30 = 0;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
