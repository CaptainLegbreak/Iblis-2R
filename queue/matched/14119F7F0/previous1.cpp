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

struct List_1407245B0
{
    void** ppElements;
    int nSize;
    int nAllocated;
    int nCapacity;
};

void sub_00000001407245B0(List_1407245B0* pList);   // 0x00000001407245B0

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14119F7F0
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int aHasBits[1];
    int nCachedSize;
    Message_140752410* pField0;
    ProtoString_1413B9650* pField1;
    ProtoString_1413B9650* pField2;
    void* pElements;
    int nSize;
    int nCapacity;
    int nPackedSize;
    List_1407245B0 tList;
    long long nValue60;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014119F7F0
void Message_14119F7F0::Clear()
{
    if (aHasBits[0] & 0x27)
    {
        if (HasBit(0))
        {
            if (pField0)
                pField0->Clear();
        }
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (HasBit(1))
        {
            if (pField1 != pEmpty)
                pField1->Clear();
        }
        if (HasBit(2))
        {
            if (pField2 != pEmpty)
                pField2->Clear();
        }
        nValue60 = 0;
    }
    nSize = 0;
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
