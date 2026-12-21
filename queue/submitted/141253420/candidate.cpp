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

struct UnknownField_141253420
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141253420
{
    UnknownField_141253420* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141253420
{
    UnknownFields_141253420* pFields;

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

struct Message_140754770
{
    void Clear();   // 0x0000000140754770
};

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Child_141253420
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141253420 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140754770* pSub18;           // 0x18
    Message_140752410* pSub20;           // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 3)
        {
            if (HasBit(0) && pSub18)
                pSub18->Clear();
            if (HasBit(1) && pSub20)
                pSub20->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141253420
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141253420 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_141253420* pChild18;              // 0x18
    ProtoString_1413B9650* pStr20;          // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141253420
void Message_141253420::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pChild18)
            pChild18->Clear();
        if (HasBit(1) && pStr20 != g_0000000141DEAF58)
            pStr20->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
