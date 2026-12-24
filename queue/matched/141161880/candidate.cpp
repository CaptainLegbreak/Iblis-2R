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
void sub_00000001406B48B0(List_1406B48B0* pField);   // 0x00000001406B48B0

struct Message_141161880
{
    void* pVtable;                           // 0x00
    UnknownFieldSet tMetadata;               // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    Message_1406E2710* pA;                      // 0x18
    Message_1411186D0* pB;                      // 0x20
    List_1406B48B0 tRepeated;                  // 0x28
};

// 0x0000000141161880
void sub_0000000141161880(Message_141161880* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                pMessage->pA->Clear();
        }
        const bool bHasB = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasB)
        {
            if (pMessage->pB)
                pMessage->pB->Clear();
        }
    }
    sub_00000001406B48B0(&pMessage->tRepeated);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
