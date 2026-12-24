// Clears the message: its string, number and child when set, its list, its presence bits and its unknown fields.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// protobuf's release GOOGLE_DCHECK (stubs/common.h): its dead LogFinisher/LogMessage temporaries keep rcx's home slot.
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

#define GOOGLE_DCHECK(EXPRESSION) \
    while (false) (EXPRESSION) ? (void)0 : LogFinisher() = LogMessage(3, __FILE__, __LINE__) << "CHECK failed: " #EXPRESSION ": "

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct UnknownField_1411C9000
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_1411C9000
{
    UnknownField_1411C9000* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411C9000
{
    UnknownFields_1411C9000* pFields;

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

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;
    int nCount;
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Kind_1411C9000
{
    virtual ~Kind_1411C9000();
};

struct Child_1411C9000
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411C9000 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Kind_1411C9000* pKind;                  // 0x18
    int nKindCase;                          // 0x20

    void ClearKind()
    {
        switch (nKindCase)
        {
        case 2:
            delete pKind;
            break;
        }
        nKindCase = 0;
    }

    void Clear()
    {
        ClearKind();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411C9000
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411C9000 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_14132B2C0* pName;           // 0x18
    unsigned long long nValue;              // 0x20
    Child_1411C9000* pChild;                // 0x28
    List_1406B48B0 tList;                   // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411C9000
void Message_1411C9000::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pName != g_0000000141CFBD30)
            pName->Clear();
        nValue = 0;
        if (HasBit(2) && pChild)
            pChild->Clear();
    }
    sub_00000001406B48B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
