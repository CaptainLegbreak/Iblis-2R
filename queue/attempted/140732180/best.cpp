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

void sub_140748E70_Clear(void* pMessage);   // 0x0000000140748E70
void sub_14073F9D0_Clear(void* pMessage);   // 0x000000014073F9D0

struct Message_140732180
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    void* pFirst;
    ProtoString_1413B9650* pName;
    void* pSecond;
    int nValue;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140732180
void Message_140732180::Clear()
{
    if (nHasBits & 15)
    {
        if ((nHasBits & 1) && pFirst)
            sub_140748E70_Clear(pFirst);
        nValue = 0;
        if (HasBit(2) && pName != g_0000000141DEAF58)
            pName->Clear();
        if (HasBit(3) && pSecond)
            sub_14073F9D0_Clear(pSecond);
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
