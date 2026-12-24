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

struct Message_1406E4A70
{
    void Clear();   // 0x00000001406E4A70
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
};
void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Message_141229A40
{
    void* pVtbl;                         // 0x00
    UnknownFieldSet tUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x04];
    Message_1406E4A70* pSub;                          // 0x18
    List_1406B48B0 list20;               // 0x20
    char unk0x30[0x08];
    int n38;                             // 0x38

    void Clear();
};

// 0x0000000141229A40
void Message_141229A40::Clear()
{
    if (aHasBits[0] & 5)
    {
        if ((aHasBits[0] & 1) && pSub)
            pSub->Clear();
        n38 = 0;
    }
    sub_00000001406B48B0(&list20);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
