// Clears the message: its numbers, flag, strings and child when set, its presence bits and its unknown fields.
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

struct UnknownField_1411979D0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411979D0
{
    UnknownField_1411979D0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411979D0
{
    UnknownFields_1411979D0* pFields;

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

struct Message_141179810
{
    void Clear();   // 0x0000000141179810
};

struct Message_1411979D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411979D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long aValues[2];          // 0x18
    ProtoString_1413B9650* pFirst;          // 0x28
    ProtoString_1413B9650* pSecond;         // 0x30
    ProtoString_1413B9650* pThird;          // 0x38
    ProtoString_1413B9650* pFourth;         // 0x40
    unsigned long long nValue;              // 0x48
    Message_141179810* pChild;              // 0x50
    bool bFlag;                             // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411979D0
void Message_1411979D0::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        auto* pEmpty = g_0000000141DEAF58;
        memset(aValues, 0, sizeof(aValues));
        bFlag = false;
        if (HasBit(3) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(4) && pSecond != pEmpty)
            pSecond->Clear();
        if (HasBit(5) && pThird != pEmpty)
            pThird->Clear();
        if (HasBit(6) && pFourth != pEmpty)
            pFourth->Clear();
        nValue = 0;
    }
    if (HasBit(8) && pChild)
        pChild->Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
