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

struct UnknownField_141288CF0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141288CF0
{
    UnknownField_141288CF0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141288CF0
{
    UnknownFields_141288CF0* pFields;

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

struct Message_141288CF0;
void sub_0000000141288C60(Message_141288CF0* pThis);   // 0x0000000141288C60

struct Message_141288CF0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141288CF0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pValue0;
    ProtoString_1413B9650* pValue1;
    ProtoString_1413B9650* pValue2;
    ProtoString_1413B9650* pValue5;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141288CF0
void Message_141288CF0::Clear()
{
    if (aHasBits[0] & 0x27)
    {
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(0) && pValue0 != pEmpty)
            pValue0->Clear();
        if (HasBit(1) && pValue1 != pEmpty)
            pValue1->Clear();
        if (HasBit(2) && pValue2 != pEmpty)
            pValue2->Clear();
        if (HasBit(5) && pValue5 != pEmpty)
            pValue5->Clear();
    }
    sub_0000000141288C60(this);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
