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
    int nAllocated;
    int nCapacity;
};

void sub_00000001407245B0(List_1407245B0* pList);   // 0x00000001407245B0

struct Message_1411D33B0;
void sub_00000001411D33B0(Message_1411D33B0* pMessage);   // 0x00000001411D33B0

struct Message_1411D3E60
{
    void* pVtbl;                // 0x00
    UnknownFieldSet tUnknown;   // 0x08
    unsigned int nHasBits;               // 0x10
    int nCachedSize;            // 0x14
    unsigned long long nValue18;
    Message_1411D33B0* pChild1;
    Message_1411D33B0* pChild2;
    int aValues30[2];
    List_1407245B0 tList;
    unsigned long long aValues50[2];

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411D3E60
void Message_1411D3E60::Clear()
{
    if (nHasBits & 0xDF)
    {
        memset(aValues30, 0, sizeof(aValues30));
        memset(aValues50, 0, sizeof(aValues50));
        nValue18 = 0;
        if (HasBit(1) && pChild1)
            sub_00000001411D33B0(pChild1);
        if (HasBit(2) && pChild2)
            sub_00000001411D33B0(pChild2);
    }
    sub_00000001407245B0(&tList);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
