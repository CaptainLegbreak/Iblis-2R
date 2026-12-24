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

struct UnknownField_1411CEA80
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_1411CEA80
{
    UnknownField_1411CEA80* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411CEA80
{
    UnknownFields_1411CEA80* pFields;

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

struct Message_1406E4A70
{
    void Clear();   // 0x00000001406E4A70
};

struct Message_1406E2710
{
    void Clear();   // 0x00000001406E2710
};

struct Child_1411CEA80
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411CEA80 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406E4A70* pSub18;           // 0x18
    Message_1406E2710* pSub20;           // 0x20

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

struct Message_1411CEA80
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411CEA80 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_1411CEA80* pChild18;              // 0x18
    ProtoString_14132B2C0* pStr20;          // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411CEA80
void Message_1411CEA80::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pChild18)
            pChild18->Clear();
        if (HasBit(1) && pStr20 != g_0000000141CFBD30)
            pStr20->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
