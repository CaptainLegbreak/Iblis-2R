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

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14119CD90
{
    void Clear();   // 0x000000014119CD90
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

struct Message_141264A10
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140752410* pChild0;
    Message_14119CD90* pChild1;
    List_1407245B0 tList;
    void* pElements;
    int nSize;
    int nCapacity;
    int nValue50;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141264A10
void Message_141264A10::Clear()
{
    if (nHasBits & 7)
    {
        if (HasBit(0) && pChild0)
            pChild0->Clear();
        if (HasBit(1) && pChild1)
            pChild1->Clear();
        nValue50 = 0;
    }
    sub_00000001407245B0(&tList);
    nSize = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
