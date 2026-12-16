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

struct UnknownField_141227AF0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141227AF0
{
    UnknownField_141227AF0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141227AF0
{
    UnknownFields_141227AF0* pFields;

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

struct Child_141227AF0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141227AF0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int nValue18;                           // 0x18
    int nValue1C;                           // 0x1C
    ProtoString_1413B9650* pStr20;          // 0x20
    ProtoString_1413B9650* pStr28;          // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xF)
        {
            auto* pEmpty = g_0000000141DEAF58;
            memset(&nValue18, 0, (char*)&nValue1C - (char*)&nValue18 + sizeof(nValue1C));
            if (HasBit(2) && pStr20 != pEmpty)
                pStr20->Clear();
            if (HasBit(3) && pStr28 != pEmpty)
                pStr28->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141227AF0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141227AF0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_141227AF0* pChild18;              // 0x18
    int nValue20;                           // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141227AF0
void Message_141227AF0::Clear()
{
    if (aHasBits[0] & 3)
    {
        nValue20 = 0;
        if (HasBit(1) && pChild18)
            pChild18->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
