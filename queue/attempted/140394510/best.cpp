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

struct UnknownField_140394510
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_140394510
{
    UnknownField_140394510* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_140394510
{
    UnknownFields_140394510* pFields;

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

struct Message_1410F52F0;
void sub_00000001410F52F0(Message_1410F52F0* pThis);   // 0x00000001410F52F0

struct Message_1411FA320;
void sub_00000001411FA320(Message_1411FA320* pThis);   // 0x00000001411FA320

struct Child1_140394510
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140394510 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    Message_1410F52F0* pChild;              // 0x20
    ProtoString_14132B2C0* pName;           // 0x28
    int nValue30;                           // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xF)
        {
            nValue18 = 0;
            if (HasBit(1) && pChild)
                sub_00000001410F52F0(pChild);
            if (HasBit(2) && pName != g_0000000141CFBD30)
                pName->Clear();
            nValue30 = 0;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child2_140394510
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140394510 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    bool bValue20;                          // 0x20

    void Clear()
    {
        memset(&nValue18, 0, (char*)&bValue20 - (char*)&nValue18 + sizeof(bValue20));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_140394510
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_140394510 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child1_140394510* pFirst;               // 0x18
    unsigned long long nValue20;            // 0x20
    Message_1411FA320* pThird;              // 0x28
    Child2_140394510* pFourth;              // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140394510
void Message_140394510::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        nValue20 = 0;
        if (HasBit(2) && pThird)
            sub_00000001411FA320(pThird);
        if (HasBit(3) && pFourth)
            pFourth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
