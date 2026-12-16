// Clears the message: its scalars and strings when set, its presence bits and its unknown fields.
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

struct UnknownField_1412BFA50
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412BFA50
{
    UnknownField_1412BFA50* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412BFA50
{
    UnknownFields_1412BFA50* pFields;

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


struct Message_1412BFA50
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412BFA50 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    ProtoString_1413B9650* pFirst;          // 0x20
    ProtoString_1413B9650* pSecond;         // 0x28
    bool bFlag30;                           // 0x30
    bool bFlag31;                           // 0x31
    bool bFlag32;                           // 0x32
    bool bFlag33;                           // 0x33
    bool bFlag34;                           // 0x34
    ProtoString_1413B9650* pThird;          // 0x38
    ProtoString_1413B9650* pFourth;         // 0x40
    ProtoString_1413B9650* pFifth;          // 0x48
    int nValue50;                           // 0x50

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412BFA50
void Message_1412BFA50::Clear()
{
    auto* pEmpty = g_0000000141DEAF58;
    if (aHasBits[0] & 0xFF)
    {
        memset(&nValue18, 0, sizeof(nValue18));
        memset(&bFlag30, 0, 3);
        if (HasBit(3) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(4) && pSecond != pEmpty)
            pSecond->Clear();
        if (HasBit(7) && pThird != pEmpty)
            pThird->Clear();
    }
    if (aHasBits[0] & 0x1F00)
    {
        memset(&bFlag33, 0, 2);
        nValue50 = 0;
        if (HasBit(11) && pFourth != pEmpty)
            pFourth->Clear();
        if (HasBit(12) && pFifth != pEmpty)
            pFifth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
