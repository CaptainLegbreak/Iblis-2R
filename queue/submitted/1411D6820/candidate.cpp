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

// protobuf's release GOOGLE_DCHECK: dead code whose temporaries keep rcx's home slot.
#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct UnknownField
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields
{
    UnknownField* pData;        // 0x00
    unsigned long long nSize;   // 0x08
};

struct UnknownFieldSet
{
    UnknownFields* pFields;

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

struct Item_1407245B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct List_1407245B0
{
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
};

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

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_1411D6820
{
    void* pVtbl;                // 0x00
    UnknownFieldSet tUnknown;   // 0x08
    unsigned int nHasBits;               // 0x10
    int nCachedSize;            // 0x14
    unsigned long long nValue;
    ProtoString_1413B9650* pFirst;
    ProtoString_1413B9650* pSecond;
    List_1407245B0 items;
    unsigned long long nCapacity;
    int aValues[3];

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411D6820
void Message_1411D6820::Clear()
{
    if (nHasBits & 0x2F)
    {
        const auto* pEmpty = g_0000000141DEAF58;
        memset(aValues, 0, sizeof(aValues));
        nValue = 0;
        if (HasBit(2) && pFirst != pEmpty)
            pFirst->Clear();
        if (HasBit(3) && pSecond != pEmpty)
            pSecond->Clear();
    }
    sub_00000001407245B0(&items);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
