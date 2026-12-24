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

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_141179810
{
    void Clear();   // 0x0000000141179810
};

struct Message_141222150
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_141179810* pChild;
    List_1407245B0 tList;
    char _unk0x30[8];
    unsigned long long nValue;

    void Clear();
};

// 0x0000000141222150
void Message_141222150::Clear()
{
    if (nHasBits & 5)
    {
        if ((nHasBits & 1) && pChild)
            pChild->Clear();
        nValue = 0;
    }
    sub_00000001407245B0(&tList);
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
