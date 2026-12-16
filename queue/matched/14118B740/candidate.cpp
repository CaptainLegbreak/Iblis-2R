// Clears the message: its strings and child when set, its scalars, its presence bits and its unknown fields.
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


struct UnknownField_14118B740
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14118B740
{
    UnknownField_14118B740* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14118B740
{
    UnknownFields_14118B740* pFields;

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

struct Child_14118B740
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14118B740 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int nValue;                             // 0x18

    void Clear()
    {
        memset(&nValue, 0, sizeof(nValue));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14118B740
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14118B740 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pString0;        // 0x18
    ProtoString_1413B9650* pString1;        // 0x20
    ProtoString_1413B9650* pString2;        // 0x28
    ProtoString_1413B9650* pString3;        // 0x30
    ProtoString_1413B9650* pString4;        // 0x38
    ProtoString_1413B9650* pString5;        // 0x40
    ProtoString_1413B9650* pString6;        // 0x48
    int nValue50;                           // 0x50
    unsigned char aValues54[10];            // 0x54
    Child_14118B740* pChild;                // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014118B740
void Message_14118B740::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(0) && pString0 != pEmpty)
            pString0->Clear();
        if (HasBit(1) && pString1 != pEmpty)
            pString1->Clear();
        if (HasBit(2) && pString2 != pEmpty)
            pString2->Clear();
        if (HasBit(3) && pString3 != pEmpty)
            pString3->Clear();
        if (HasBit(4) && pString4 != pEmpty)
            pString4->Clear();
        if (HasBit(5) && pString5 != pEmpty)
            pString5->Clear();
        if (HasBit(6) && pString6 != pEmpty)
            pString6->Clear();
        nValue50 = 0;
    }
    if (aHasBits[0] & 0xFF00)
    {
        memset(aValues54, 0, sizeof(aValues54));
        if (HasBit(15) && pChild)
            pChild->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
