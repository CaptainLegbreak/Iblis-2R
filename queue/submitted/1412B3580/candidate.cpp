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

struct RepeatedField_1412B3580
{
    void* pElements;
    int nSize;
    int nCapacity;

    void Clear()
    {
        nSize = 0;
    }
};

struct RepeatedStrings_1412B3580
{
    ProtoString_1413B9650** ppStrings;
    int nStrings;
    int nCapacity;
    int nAllocated;

    void Clear()
    {
        for (int i = 0; i < nStrings; ++i)
            ppStrings[i]->Clear();
        nStrings = 0;
    }
};

struct Message_1412B3580
{
    void* pVtbl;
    UnknownFieldSet tUnknown;
    unsigned int nHasBits;
    int nCachedSize;
    ProtoString_1413B9650* pField1;
    RepeatedStrings_1412B3580 tStrings;
    RepeatedField_1412B3580 tFirst;
    int nFirstCachedSize;
    unsigned char aValues[6];
    char unk52[6];
    RepeatedField_1412B3580 tSecond;
    int nSecondCachedSize;
    RepeatedField_1412B3580 tThird;
    int nThirdCachedSize;
    int nValue84;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412B3580
void Message_1412B3580::Clear()
{
    if (nHasBits & 0x73)
    {
        memset(aValues, 0, sizeof(aValues));
        if (HasBit(1))
        {
            if (pField1 != g_0000000141DEAF58)
                pField1->Clear();
        }
        nValue84 = 0;
    }
    tStrings.Clear();
    tFirst.Clear();
    tSecond.Clear();
    tThird.Clear();
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.Clear();
}
