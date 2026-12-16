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

struct UnknownField_1411BEA40
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411BEA40
{
    UnknownField_1411BEA40* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411BEA40
{
    UnknownFields_1411BEA40* pFields;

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

struct Message_1411775B0;
void sub_00000001411775B0(Message_1411775B0* pMessage);   // 0x00000001411775B0

struct Message_1411BEA40
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411BEA40 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1411775B0* pChild;
    ProtoString_1413B9650* pFirst;
    ProtoString_1413B9650* pSecond;
    ProtoString_1413B9650* pThird;
    int nValue;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411BEA40
void Message_1411BEA40::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        if (HasBit(0) && pChild)
            sub_00000001411775B0(pChild);
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nValue = 0;
        if (HasBit(2) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(3) && pSecond != pEmpty)
            pSecond->Clear();
        if (HasBit(4) && pThird != pEmpty)
            pThird->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
