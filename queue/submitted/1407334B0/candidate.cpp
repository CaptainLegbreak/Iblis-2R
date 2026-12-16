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

struct UnknownField_1407334B0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1407334B0
{
    UnknownField_1407334B0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1407334B0
{
    UnknownFields_1407334B0* pFields;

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

struct RepeatedField_1407334B0
{
    void* pElements;   // 0x00
    int nSize;         // 0x08
    int nTotal;        // 0x0C

    void Clear()
    {
        nSize = 0;
    }
};

struct Message_1407334B0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1407334B0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int aValues18[2];
    RepeatedField_1407334B0 tFirst;
    int aValues30[2];
    ProtoString_1413B9650* pName;
    int aValues40[2];
    RepeatedField_1407334B0 tSecond;
    RepeatedField_1407334B0 tThird;
    int aValues68[2];
    int nValue70;
    bool bValue74;
    unsigned char aValues75[19];
    int aValues88[3];

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001407334B0
void Message_1407334B0::Clear()
{
    if (aHasBits[0] & 0xFB)
    {
        memset(aValues18, 0, sizeof(aValues18));
        memset(aValues30, 0, sizeof(aValues30));
        memset(aValues40, 0, sizeof(aValues40));
        if (HasBit(5) && pName != g_0000000141DEAF58)
            pName->Clear();
    }
    if (aHasBits[0] & 0xF900)
    {
        memset(aValues68, 0, sizeof(aValues68));
        bValue74 = false;
    }
    if (aHasBits[0] & 0xFF0000)
    {
        memset(aValues75, 0, sizeof(aValues75));
        nValue70 = 0;
    }
    memset(aValues88, 0, sizeof(aValues88));
    tFirst.Clear();
    tSecond.Clear();
    tThird.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
