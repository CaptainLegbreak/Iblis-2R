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

struct UnknownField_14116B310
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_14116B310
{
    UnknownField_14116B310* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14116B310
{
    UnknownFields_14116B310* pFields;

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

struct Message_1406E2710
{
    void Clear();   // 0x00000001406E2710
};

struct Message_1411186D0
{
    void Clear();   // 0x00000001411186D0
};

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;
    int nCount;
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct RepeatedField_14116B310
{
    void* pElements;   // 0x00
    int nSize;         // 0x08
    int nTotal;        // 0x0C

    void Clear()
    {
        nSize = 0;
    }
};

struct Child_14116B310
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14116B310 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406E2710* pChild;              // 0x18
    ProtoString_14132B2C0* pFirst;          // 0x20
    ProtoString_14132B2C0* pSecond;         // 0x28
    RepeatedField_14116B310 tRepeated;      // 0x30
    int nRepeatedCachedSize;                // 0x40
    int nPad44;                             // 0x44
    List_1406B48B0 tList;                   // 0x48
    char pad58[0x8];                        // 0x58
    unsigned long long nValue;              // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x27)
        {
            if (HasBit(0) && pChild)
                pChild->Clear();
            auto* pEmpty = g_0000000141CFBD30;
            if (HasBit(1) && pFirst != pEmpty)
                pFirst->Clear();
            if (HasBit(2) && pSecond != pEmpty)
                pSecond->Clear();
            nValue = 0;
        }
        tRepeated.Clear();
        sub_00000001406B48B0(&tList);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14116B310
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14116B310 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406E2710* pFirst;              // 0x18
    Message_1406E2710* pSecond;             // 0x20
    Message_1411186D0* pThird;              // 0x28
    Child_14116B310* pFourth;               // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014116B310
void Message_14116B310::Clear()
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
