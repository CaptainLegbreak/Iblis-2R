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

struct UnknownField_1412A28E0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412A28E0
{
    UnknownField_1412A28E0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412A28E0
{
    UnknownFields_1412A28E0* pFields;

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

struct Message_141189DB0;
void sub_0000000141189DB0(Message_141189DB0* pThis);   // 0x0000000141189DB0

struct Child1_1412A28E0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412A28E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    int nValue28;                           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 7)
        {
            auto* pEmpty = g_0000000141DEAF58;
            if (HasBit(0) && pFirst != pEmpty)
                pFirst->Clear();
            nValue28 = 0;
            if (HasBit(2) && pSecond != pEmpty)
                pSecond->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141189DB0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412A28E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10

    void Clear()
    {
        sub_0000000141189DB0(this);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1412A28E0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412A28E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child1_1412A28E0* pFirst;               // 0x18
    int nValue20;                           // 0x20
    short nValue24;                         // 0x24
    bool bValue26;                          // 0x26
    bool bValue27;                          // 0x27
    unsigned long long nValue28;            // 0x28
    Message_141189DB0* pSecond;             // 0x30
    int nValue38;                           // 0x38

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412A28E0
void Message_1412A28E0::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        memset(&nValue20, 0, (char*)&bValue26 - (char*)&nValue20 + sizeof(bValue26));
        if (HasBit(1) && pFirst)
            pFirst->Clear();
        nValue28 = 0;
        if (HasBit(6) && pSecond)
            pSecond->Clear();
        nValue38 = 0;
    }
    bValue27 = false;
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
