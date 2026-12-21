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

struct UnknownField_1412A4B10
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412A4B10
{
    UnknownField_1412A4B10* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412A4B10
{
    UnknownFields_1412A4B10* pFields;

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

struct ExtensionSet_1412A4B10
{
    char aData[0x28];
};

void sub_0000000140AAA880(ExtensionSet_1412A4B10* pThis);   // 0x0000000140AAA880
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct SubMessage_1411C5D90;
void sub_00000001411C5D90(SubMessage_1411C5D90* pThis);   // 0x00000001411C5D90
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_1412A4B10
{
    void* pVtbl;                            // 0x00
    ExtensionSet_1412A4B10 tExtensions;     // 0x08
    UnknownFieldSet_1412A4B10 tUnknown;     // 0x30
    unsigned int aHasBits[1];               // 0x38
    int nCachedSize;                        // 0x3C
    unsigned long long nValue40;            // 0x40
    SubMessage_1411C5D90* pSub48;           // 0x48
    SubMessage_1411C5D90* pSub50;           // 0x50
    ProtoString_1413B9650* pStr58;          // 0x58
    ProtoString_1413B9650* pStr60;          // 0x60
    ProtoString_1413B9650* pStr68;          // 0x68
    unsigned long long nValue70;            // 0x70
    unsigned long long nValue78;            // 0x78

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412A4B10
void Message_1412A4B10::Clear()
{
    sub_0000000140AAA880(&tExtensions);
    if (aHasBits[0] & 0xFF)
    {
        memset(&nValue70, 0, (char*)&nValue78 - (char*)&nValue70 + sizeof(nValue78));
        nValue40 = 0;
        if (HasBit(1) && pSub48)
            sub_00000001411C5D90(pSub48);
        if (HasBit(2) && pSub50)
            sub_00000001411C5D90(pSub50);
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(3) && pStr58 != pEmpty)
            pStr58->Clear();
        if (HasBit(4) && pStr60 != pEmpty)
            pStr60->Clear();
        if (HasBit(5) && pStr68 != pEmpty)
            pStr68->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
