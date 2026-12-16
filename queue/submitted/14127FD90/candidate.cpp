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

struct UnknownField_14127FD90
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14127FD90
{
    UnknownField_14127FD90* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14127FD90
{
    UnknownFields_14127FD90* pFields;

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

struct Message_14123FC90;
void sub_000000014123FC90(Message_14123FC90* pThis);   // 0x000000014123FC90

struct Message_14127EE70;
void sub_000000014127EE70(Message_14127EE70* pThis);   // 0x000000014127EE70

struct Child1_14127FD90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14127FD90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    Message_14123FC90* pChild;              // 0x20
    ProtoString_1413B9650* pName;           // 0x28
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
                sub_000000014123FC90(pChild);
            if (HasBit(2) && pName != g_0000000141DEAF58)
                pName->Clear();
            nValue30 = 0;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child2_14127FD90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14127FD90 tUnknown;     // 0x08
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

struct Message_14127FD90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14127FD90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child1_14127FD90* pFirst;               // 0x18
    unsigned long long nValue20;            // 0x20
    Message_14127EE70* pThird;              // 0x28
    Child2_14127FD90* pFourth;              // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014127FD90
void Message_14127FD90::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        nValue20 = 0;
        if (HasBit(2) && pThird)
            sub_000000014127EE70(pThird);
        if (HasBit(3) && pFourth)
            pFourth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
