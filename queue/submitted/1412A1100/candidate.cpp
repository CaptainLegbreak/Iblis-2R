// Clears the message: its scalars, children and strings when set, its presence bits and its unknown fields.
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

struct UnknownField_1412A1100
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412A1100
{
    UnknownField_1412A1100* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412A1100
{
    UnknownFields_1412A1100* pFields;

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
    void Clear();   // 0x0000000140752410
};

struct Message_1411845B0
{
    void Clear();   // 0x00000001411845B0
};

struct Message_141189E70
{
    void Clear();   // 0x0000000141189E70
};

struct Message_1412A1100
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412A1100 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pFirst;              // 0x18
    ProtoString_1413B9650* pName;           // 0x20
    unsigned long long nValue28;            // 0x28
    unsigned long long nValue30;            // 0x30
    Message_1411845B0* pSecond;             // 0x38
    bool bFlag40;                           // 0x40
    bool bFlag41;                           // 0x41
    bool bFlag42;                           // 0x42
    bool bFlag43;                           // 0x43
    bool bFlag44;                           // 0x44
    Message_141189E70* pThird;              // 0x48
    unsigned long long nValue50;            // 0x50
    ProtoString_1413B9650* pText;           // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412A1100
void Message_1412A1100::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        memset(&nValue28, 0, 0x10);
        memset(&bFlag40, 0, 3);
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pName != g_0000000141DEAF58)
            pName->Clear();
        if (HasBit(5) && pSecond)
            pSecond->Clear();
    }
    if (aHasBits[0] & 0x1F00)
    {
        memset(&bFlag43, 0, 2);
        if (HasBit(8) && pThird)
            pThird->Clear();
        nValue50 = 0;
        if (HasBit(11) && pText != g_0000000141DEAF58)
            pText->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
