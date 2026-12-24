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

struct UnknownField_141122420
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_141122420
{
    UnknownField_141122420* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141122420
{
    UnknownFields_141122420* pFields;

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

struct Message_1411186D0
{
    void Clear();   // 0x00000001411186D0
};

struct Message_1406CF230
{
    void Clear();   // 0x00000001406CF230
};

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;
    int nCount;
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Deletable_141122420
{
    virtual void Destroy(int nFlags);
};

struct Message_141122420
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141122420 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1411186D0* pFirst;
    Message_1406CF230* pSecond;
    ProtoString_14132B2C0* pName;
    List_1406B48B0 tList;
    void* pStorage;
    int nValue;
    int nOther;
    Deletable_141122420* pValue;
    int nKind;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141122420
void Message_141122420::Clear()
{
    if (aHasBits[0] & 0x2F)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pName != g_0000000141CFBD30)
            pName->Clear();
        nValue = 1;
        nOther = 0;
    }
    sub_00000001406B48B0(&tList);
    switch (nKind)
    {
    case 110:
        if (pValue)
            pValue->Destroy(1);
        break;
    }
    nKind = 0;

    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
