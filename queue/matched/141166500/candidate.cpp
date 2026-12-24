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

struct Message_1406D9170;
struct Message_1406E2710
{
    void Message_1406E2710::Clear();   // 0x00000001406E2710
};

struct Message_1406CDC10;
struct Message_1411186D0
{
    void Message_1411186D0::Clear();   // 0x00000001411186D0
};

struct Message_1406CFCD0;
void sub_0000000141119770(Message_1406CFCD0* pMessage);   // 0x0000000141119770

struct Message_141166500
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    Message_1406D9170* pChild0;
    Message_1406CDC10* pChild1;
    Message_1406CFCD0* pChild2;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141166500
void Message_141166500::Clear()
{
    if (nHasBits & 7)
    {
        if (HasBit(0) && pChild0)
            ((Message_1406E2710*)(pChild0))->Clear();
        if (HasBit(1) && pChild1)
            ((Message_1411186D0*)(pChild1))->Clear();
        if (HasBit(2) && pChild2)
            sub_0000000141119770(pChild2);
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
