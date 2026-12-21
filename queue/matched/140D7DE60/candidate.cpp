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

struct Message_140748E70
{
    void Clear();   // 0x0000000140748E70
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
    int nCapacity;
    int nAllocated;
};

void sub_00000001407245B0(List_1407245B0* pList);   // 0x00000001407245B0

struct Message_14073F9D0
{
    void Clear();   // 0x000000014073F9D0
};

struct Message_140D7DE60
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_140748E70* pChild;
    List_1407245B0 tFirst;
    List_1407245B0 tSecond;
    unsigned long long aValues[2];
    Message_14073F9D0* pOther;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000140D7DE60
void Message_140D7DE60::Clear()
{
    if (nHasBits & 0x39)
    {
        memset(aValues, 0, sizeof(aValues));
        if (HasBit(0) && pChild)
            pChild->Clear();
        if (HasBit(5) && pOther)
            pOther->Clear();
    }
    sub_00000001407245B0(&tFirst);
    sub_00000001407245B0(&tSecond);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
