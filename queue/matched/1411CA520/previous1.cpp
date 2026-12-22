// Clears the message: its strings when set, its scalars, its presence bits and its unknown fields.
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


struct UnknownField_1411CA520
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411CA520
{
    UnknownField_1411CA520* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411CA520
{
    UnknownFields_1411CA520* pFields;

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

struct Message_1411CA520
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411CA520 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pString0;        // 0x18
    ProtoString_1413B9650* pString1;        // 0x20
    ProtoString_1413B9650* pString2;        // 0x28
    ProtoString_1413B9650* pString3;        // 0x30
    ProtoString_1413B9650* pString4;        // 0x38
    int nValue40;                           // 0x40
    bool bValue44;                          // 0x44
    bool bValue45;                          // 0x45
    ProtoString_1413B9650* pString8;        // 0x48
    ProtoString_1413B9650* pString9;        // 0x50
    ProtoString_1413B9650* pString10;       // 0x58
    ProtoString_1413B9650* pString11;       // 0x60
    ProtoString_1413B9650* pString12;       // 0x68

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411CA520
void Message_1411CA520::Clear()
{
    unsigned int nBits = aHasBits[0];
    auto* pEmpty = g_0000000141DEAF58;
    if (nBits & 0x000000FFu)
    {
        memset(&nValue40, 0, reinterpret_cast<char*>(&bValue45) - reinterpret_cast<char*>(&nValue40) + sizeof(bValue45));
        if ((nBits & 0x00000001u) && pString0 != pEmpty)
            pString0->Clear();
        if (HasBit(1) && pString1 != pEmpty)
            pString1->Clear();
        if (HasBit(2) && pString2 != pEmpty)
            pString2->Clear();
        if (HasBit(3) && pString3 != pEmpty)
            pString3->Clear();
        if (HasBit(4) && pString4 != pEmpty)
            pString4->Clear();
    }
    if (aHasBits[0] & 0x1F00)
    {
        if (HasBit(8) && pString8 != pEmpty)
            pString8->Clear();
        if (HasBit(9) && pString9 != pEmpty)
            pString9->Clear();
        if (HasBit(10) && pString10 != pEmpty)
            pString10->Clear();
        if (HasBit(11) && pString11 != pEmpty)
            pString11->Clear();
        if (HasBit(12) && pString12 != pEmpty)
            pString12->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
