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

struct Message_140752410
{
    void Clear_140752410();   // 0x0000000140752410
};

struct Message_1411A6AE0
{
    void Clear_1411A6AE0();   // 0x00000001411A6AE0
};

struct Message_1411FBAF0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    Message_140752410* pValue18;
    Message_140752410* pValue20;
    Message_1411A6AE0* pValue28;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411FBAF0
void Message_1411FBAF0::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pValue18)
            pValue18->Clear_140752410();
        if (HasBit(1) && pValue20)
            pValue20->Clear_140752410();
        if (HasBit(2) && pValue28)
            pValue28->Clear_1411A6AE0();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
