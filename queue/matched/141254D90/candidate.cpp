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

struct UnknownField_141254D90
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141254D90
{
    UnknownField_141254D90* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141254D90
{
    UnknownFields_141254D90* pFields;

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

struct Message_1411775B0
{
    void Clear();   // 0x00000001411775B0
};

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_141254D90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141254D90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_141179810* pFirst;              // 0x18
    Message_141179810* pSecond;             // 0x20
    ProtoString_1413B9650* pName1;          // 0x28
    List_1407245B0 tList;                   // 0x30
    char pad40[0x8];                        // 0x40
    Message_141179810* pThird;              // 0x48
    Message_141179810* pFourth;             // 0x50
    ProtoString_1413B9650* pName2;          // 0x58
    ProtoString_1413B9650* pName3;          // 0x60
    Message_1411775B0* pFifth;              // 0x68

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

// 0x0000000141254D90
void Message_141254D90::Clear()
{
    unsigned int nBits = aHasBits[0];
    if (nBits & 0xF7)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        nBits = aHasBits[0];
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(nBits, 2) && pName1 != pEmpty)
        {
            pName1->Clear();
            nBits = aHasBits[0];
        }
        if (HasBit(nBits, 4) && pThird)
        {
            pThird->Clear();
            nBits = aHasBits[0];
            pEmpty = g_0000000141DEAF58;
        }
        if (HasBit(nBits, 5) && pFourth)
        {
            pFourth->Clear();
            nBits = aHasBits[0];
            pEmpty = g_0000000141DEAF58;
        }
        if (HasBit(nBits, 6) && pName2 != pEmpty)
        {
            pName2->Clear();
            nBits = aHasBits[0];
        }
        if (HasBit(nBits, 7) && pName3 != pEmpty)
        {
            pName3->Clear();
            nBits = aHasBits[0];
        }
    }
    if (HasBit(nBits, 8) && pFifth)
        pFifth->Clear();
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
