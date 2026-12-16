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
    int nCapacity;
    int nAllocated;
};

void sub_00000001407245B0(List_1407245B0* pList);   // 0x00000001407245B0

struct Message_1411A47B0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    ProtoString_1413B9650* pName;
    List_1407245B0 tFirst;
    List_1407245B0 tSecond;
    int nValue;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411A47B0
void Message_1411A47B0::Clear()
{
    if (nHasBits & 3)
    {
        if (HasBit(0) && pName != g_0000000141DEAF58)
            pName->Clear();
        nValue = 0;
    }
    sub_00000001407245B0(&tFirst);
    sub_00000001407245B0(&tSecond);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
