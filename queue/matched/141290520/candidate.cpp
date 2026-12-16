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

struct Value1 { virtual void Destroy(int nFlags); };
struct Value2 { virtual void Destroy(int nFlags); };
struct Value3 { virtual void Destroy(int nFlags); };
struct Value4 { virtual void Destroy(int nFlags); };
struct Value5 { virtual void Destroy(int nFlags); };
struct Value6 { virtual void Destroy(int nFlags); };
struct Value7 { virtual void Destroy(int nFlags); };
struct Value8 { virtual void Destroy(int nFlags); };

struct Message_141290520
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    union
    {
        Value1* pValue1;
        Value2* pValue2;
        Value3* pValue3;
        Value4* pValue4;
        Value5* pValue5;
        Value6* pValue6;
        Value7* pValue7;
        Value8* pValue8;
    };
    int nKind;

    void Clear();
};

// 0x0000000141290520
void Message_141290520::Clear()
{
    switch (nKind)
    {
    case 1:
        if (pValue1)
            pValue1->Destroy(1);
        break;
    case 2:
        if (pValue2)
            pValue2->Destroy(1);
        break;
    case 3:
        if (pValue3)
            pValue3->Destroy(1);
        break;
    case 4:
        if (pValue4)
            pValue4->Destroy(1);
        break;
    case 5:
        if (pValue5)
            pValue5->Destroy(1);
        break;
    case 6:
        if (pValue6)
            pValue6->Destroy(1);
        break;
    case 7:
        if (pValue7)
            pValue7->Destroy(1);
        break;
    case 8:
        if (pValue8)
            pValue8->Destroy(1);
        break;
    }
    nKind = 0;
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
