// Clears the message: its children, strings and fields when set, its presence bits and its unknown fields.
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

struct UnknownField_1411B79D0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411B79D0
{
    UnknownField_1411B79D0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411B79D0
{
    UnknownFields_1411B79D0* pFields;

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
void sub_00000001411775B0(Message_1411775B0* pThis);   // 0x00000001411775B0

struct Message_1412A0B70;
void sub_00000001412A0B70(Message_1412A0B70* pThis);   // 0x00000001412A0B70

struct Message_1411B79D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411B79D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1411775B0* pChild0;             // 0x18
    unsigned long long nValue20;            // 0x20
    ProtoString_1413B9650* pStr3;           // 0x28
    ProtoString_1413B9650* pStr5;           // 0x30
    ProtoString_1413B9650* pStr6;           // 0x38
    int nValue40;                           // 0x40
    bool bValue44;                          // 0x44
    Message_1412A0B70* pChild7;             // 0x48
    ProtoString_1413B9650* pStr9;           // 0x50
    ProtoString_1413B9650* pStr10;          // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    static bool HasBit(unsigned int nBits, int nBit)
    {
        return (nBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411B79D0
void Message_1411B79D0::Clear()
{
    ProtoString_1413B9650* pEmpty;
    unsigned int nBits = aHasBits[0];
    if (nBits & 0xFF)
    {
        memset(&nValue20, 0, sizeof(nValue20));
        if (HasBit(nBits, 0) && pChild0)
            sub_00000001411775B0(pChild0);
        nBits = aHasBits[0];
        pEmpty = g_0000000141DEAF58;
        if (HasBit(nBits, 3) && pStr3 != pEmpty)
            pStr3->Clear();
        nValue40 = 0;
        if (HasBit(5) && pStr5 != pEmpty)
            pStr5->Clear();
        if (HasBit(6) && pStr6 != pEmpty)
            pStr6->Clear();
        nBits = aHasBits[0];
        if (HasBit(nBits, 7) && pChild7)
        {
            sub_00000001412A0B70(pChild7);
            nBits = aHasBits[0];
            pEmpty = g_0000000141DEAF58;
        }
    }
    else
    {
        pEmpty = g_0000000141DEAF58;
    }
    if (aHasBits[0] & 0x700)
    {
        bValue44 = false;
        if (HasBit(9) && pStr9 != pEmpty)
            pStr9->Clear();
        if (HasBit(10) && pStr10 != pEmpty)
            pStr10->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
