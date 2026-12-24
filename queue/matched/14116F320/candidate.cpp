// Clears the message: its child messages when set, its presence bits and its unknown fields.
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

struct UnknownField_14116F320
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_14116F320
{
    UnknownField_14116F320* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14116F320
{
    UnknownFields_14116F320* pFields;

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

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Message_1406E2710
{
    void Clear();   // 0x00000001406E2710
};

struct Message_1411186D0
{
    void Clear();   // 0x00000001411186D0
};

struct Child_14116F320
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14116F320 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406E2710* pFirst;              // 0x18
    ProtoString_14132B2C0* pName;           // 0x20
    List_1406B48B0 tList;                   // 0x28
    unsigned long long nValue;              // 0x40

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xB)
        {
            if (HasBit(0) && pFirst)
                pFirst->Clear();
            if (HasBit(1) && pName != g_0000000141CFBD30)
                pName->Clear();
            nValue = 0;
        }
        sub_00000001406B48B0(&tList);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14116F320
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14116F320 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406E2710* pFirst;              // 0x18
    Message_1406E2710* pSecond;             // 0x20
    Message_1411186D0* pThird;              // 0x28
    Child_14116F320* pFourth;               // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014116F320
void Message_14116F320::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pThird)
            pThird->Clear();
        if (HasBit(3) && pFourth)
            pFourth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
