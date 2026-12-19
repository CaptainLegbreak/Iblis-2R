extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// protobuf's release GOOGLE_DCHECK (stubs/common.h): its dead LogFinisher/LogMessage temporaries keep rcx's home slot.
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

#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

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

struct UnknownField_14081B0D0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14081B0D0
{
    UnknownField_14081B0D0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14081B0D0
{
    UnknownFields_14081B0D0* pFields;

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

struct Message_14081B0D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14081B0D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;
    ProtoString_1413B9650* pSecond;
    ProtoString_1413B9650* pThird;
    ProtoString_1413B9650* pFourth;
    bool bValue;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014081B0D0
void Message_14081B0D0::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (HasBit(0) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(1) && pSecond != pEmpty)
            pSecond->Clear();
        bValue = false;
        if (HasBit(3) && pThird != pEmpty)
            pThird->Clear();
        if (HasBit(4) && pFourth != pEmpty)
            pFourth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
