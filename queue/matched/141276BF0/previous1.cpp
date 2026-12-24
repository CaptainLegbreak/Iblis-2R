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
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_141276BF0
{
    void* pVtbl;                         // 0x00
    UnknownFieldSet tUnknown;      // 0x08
    unsigned int aHasBits[1];            // 0x10
    char unk0x14[0x0C];
    int n20;                             // 0x20
    char unk0x24[0x0C];
    List_1407245B0 list30;               // 0x30
    char unk0x40[0x08];
    List_1407245B0 list48;               // 0x48
    char unk0x58[0x08];
    List_1407245B0 list60;               // 0x60

    void Clear();
};

// 0x0000000141276BF0
void Message_141276BF0::Clear()
{
    n20 = 0;
    sub_00000001407245B0(&list30);
    sub_00000001407245B0(&list48);
    sub_00000001407245B0(&list60);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
