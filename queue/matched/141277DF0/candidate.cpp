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

struct SubMessage_14119CD90;
void sub_0000000140A98A80(SubMessage_14119CD90* pMessage);   // 0x0000000140A98A80

struct Message_141277DF0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    long long nValue18;
    ProtoString_1413B9650* pField2;
    SubMessage_14119CD90* pField3;
    ProtoString_1413B9650* pField4;
    bool bValue38;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    static bool HasBit(unsigned int nBits, int nBit)
    {
        return (nBits >> nBit) & 1;
    }

    void ClearString(ProtoString_1413B9650* pString, ProtoString_1413B9650* pEmpty)
    {
        if (pString != pEmpty)
            pString->Clear();
    }

    void Clear();
};

// 0x0000000141277DF0
void Message_141277DF0::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nValue18 = 0;
        bValue38 = false;
        if (HasBit(2))
        {
            ClearString(pField2, pEmpty);
        }
        unsigned int nBits = aHasBits[0];
        if (HasBit(nBits, 3))
        {
            if (pField3)
            {
                sub_0000000140A98A80(pField3);
                nBits = aHasBits[0];
                pEmpty = g_0000000141DEAF58;
            }
        }
        if (HasBit(nBits, 4))
        {
            if (pField4 != pEmpty)
                pField4->Clear();
        }
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
