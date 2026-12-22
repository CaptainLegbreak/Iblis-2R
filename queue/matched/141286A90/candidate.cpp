// Clears the message: its strings and child when set, its scalar, its presence bits and its unknown fields.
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


struct UnknownField_141286A90
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141286A90
{
    UnknownField_141286A90* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141286A90
{
    UnknownFields_141286A90* pFields;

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

static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void ClearString(ProtoString_1413B9650* pDefault, ProtoString_1413B9650* pString)
{
    if (pString != pDefault)
        pString->Clear();
}

struct Message_141288C60;
void sub_0000000141288C60(Message_141288C60* pThis);   // 0x0000000141288C60

struct Message_141288C60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141286A90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    ProtoString_1413B9650* pThird;          // 0x28
    ProtoString_1413B9650* pFourth;         // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear(ProtoString_1413B9650* pEmpty)
    {
        if (aHasBits[0] & 0x27)
        {
            if (HasBit(0))
            ClearString(pEmpty, pFirst);
            if (HasBit(1))
            ClearString(pEmpty, pSecond);
            if (HasBit(2))
            ClearString(pEmpty, pThird);
            if (HasBit(5))
            ClearString(pEmpty, pFourth);
        }
        sub_0000000141288C60(this);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141286A90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141286A90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    unsigned long long nSecond;             // 0x20
    ProtoString_1413B9650* pThird;          // 0x28
    Message_141288C60* pFourth;               // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141286A90
void Message_141286A90::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        auto* pEmpty = g_0000000141DEAF58;
        memset(&nSecond, 0, sizeof(nSecond));
        if (HasBit(1))
            ClearString(pEmpty, pFirst);
        if (HasBit(2))
            ClearString(pEmpty, pThird);
        if (HasBit(4) && pFourth)
            pFourth->Clear(pEmpty);
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
