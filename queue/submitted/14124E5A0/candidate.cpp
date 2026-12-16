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

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
    int nCapacity;
    void* pStorage;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_14071A780
{
    void Clear();   // 0x000000014071A780
};

struct Message_14124E5A0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    ProtoString_1413B9650* pField18;
    Message_14071A780* pField20;
    Message_14071A780* pField28;
    List_1407245B0 tList;
    unsigned long long nValue;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014124E5A0
void Message_14124E5A0::Clear()
{
    if (aHasBits[0] & 0x17)
    {
        if (HasBit(0) && pField18 != g_0000000141DEAF58)
            pField18->Clear();
        if (HasBit(1) && pField20)
            pField20->Clear();
        if (HasBit(2) && pField28)
            pField28->Clear();
        nValue = 0;
    }
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
