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

struct UnknownField_1411A26C0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411A26C0
{
    UnknownField_1411A26C0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411A26C0
{
    UnknownFields_1411A26C0* pFields;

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
    int nCapacity;
    int nAllocated;
};

void sub_00000001407245B0(List_1407245B0* pList);   // 0x00000001407245B0

struct Message_14073EF30
{
    void Clear();   // 0x000000014073EF30
};

struct Message_1411A26C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411A26C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14073EF30* pChild0;
    ProtoString_1413B9650* pString1;
    List_1407245B0 tList1;
    List_1407245B0 tList2;
    int nCount;

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411A26C0
void Message_1411A26C0::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pChild0)
            pChild0->Clear();
        if (HasBit(1) && pString1 != g_0000000141DEAF58)
            pString1->Clear();
        nCount = 0;
    }
    sub_00000001407245B0(&tList1);
    sub_00000001407245B0(&tList2);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
