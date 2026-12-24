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
    void Delete();   // 0x0000000140A03A60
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

struct Item_1406B48B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct List_1406B48B0
{
    Item_1406B48B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;
    int nCapacity;
};

void sub_00000001406B48B0(List_1406B48B0* pList);   // 0x00000001406B48B0

struct Message_1406E2710
{
    void Clear();   // 0x00000001406E2710
};

struct Message_1411186D0
{
    void Clear();   // 0x00000001411186D0
};

struct Message_14116D4A0
{
    void* pVtbl;                // 0x00
    UnknownFieldSet tUnknown;   // 0x08
    unsigned int nHasBits;               // 0x10
    int nCachedSize;            // 0x14
    Message_1406E2710* pChild0;
    Message_1406E2710* pChild1;
    Message_1411186D0* pChild2;
    List_1406B48B0 tList;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014116D4A0
void Message_14116D4A0::Clear()
{
    if (nHasBits & 7)
    {
        if (HasBit(0) && pChild0)
            pChild0->Clear();
        if (HasBit(1) && pChild1)
            pChild1->Clear();
        if (HasBit(2) && pChild2)
            pChild2->Clear();
    }
    sub_00000001406B48B0(&tList);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
