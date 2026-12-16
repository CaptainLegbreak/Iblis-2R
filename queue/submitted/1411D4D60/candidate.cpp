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

struct UnknownField_1411D4D60
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411D4D60
{
    UnknownField_1411D4D60* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411D4D60
{
    UnknownFields_1411D4D60* pFields;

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
    int nAllocated;
    int nCapacity;
};
void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_1411D4D60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411D4D60 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    long long nValue18;
    ProtoString_1413B9650* pName;
    int aValues[2];
    List_1407245B0 tRepeated;
    long long nValue48;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411D4D60
void Message_1411D4D60::Clear()
{
    if (aHasBits[0] & 0x2F)
    {
        memset(aValues, 0, sizeof(aValues));
        nValue18 = 0;
        if (HasBit(1) && pName != g_0000000141DEAF58)
            pName->Clear();
        nValue48 = 0;
    }
    sub_00000001407245B0(&tRepeated);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
