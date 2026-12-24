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

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct UnknownField_1411F0B30
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_1411F0B30
{
    UnknownField_1411F0B30* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411F0B30
{
    UnknownFields_1411F0B30* pFields;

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

struct Message_140A1ED50;
void Clear(Message_140A1ED50* pThis);   // 0x0000000140A1ED50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Message_140A1C670;
void sub_0000000140A1C670(Message_140A1C670* pThis);   // 0x0000000140A1C670

struct Child_1411F0B30
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411F0B30 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nPad18;              // 0x18
    int nValue20;                           // 0x20

    void Clear()
    {
        nValue20 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411F0B30
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411F0B30 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140A1ED50* pFirst;              // 0x18
    Message_140A1ED50* pSecond;             // 0x20
    Child_1411F0B30* pChild;                // 0x28
    Message_140A1C670* pThird;              // 0x30
    unsigned long long aValues[2];          // 0x38
    Message_140A1C670* pFourth;             // 0x48
    ProtoString_14132B2C0* pName;           // 0x50
    int nValue58;                           // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411F0B30
void Message_1411F0B30::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        memset(aValues, 0, sizeof(aValues));
        if (HasBit(0) && pFirst)
            ::Clear(pFirst);
        if (HasBit(1) && pSecond)
            ::Clear(pSecond);
        if (HasBit(3) && pChild)
            pChild->Clear();
        if (HasBit(4) && pThird)
            sub_0000000140A1C670(pThird);
        if (HasBit(7) && pFourth)
            sub_0000000140A1C670(pFourth);
    }
    if (aHasBits[0] & 0x300)
    {
        if (HasBit(8) && pName != g_0000000141CFBD30)
            pName->Clear();
        nValue58 = 0;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
