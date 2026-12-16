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

struct UnknownField_141298DC0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141298DC0
{
    UnknownField_141298DC0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141298DC0
{
    UnknownFields_141298DC0* pFields;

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
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Child_141298DC0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141298DC0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    List_1407245B0 tList;                   // 0x18
    char pad28[0x08];                       // 0x28
    int nSize30;                            // 0x30

    void Clear()
    {
        nSize30 = 0;
        sub_00000001407245B0(&tList);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141298DC0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141298DC0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int nValue18;                           // 0x18
    int nValue1C;                           // 0x1C
    ProtoString_1413B9650* pStr20;          // 0x20
    int nValue28;                           // 0x28
    int nValue2C;                           // 0x2C
    Child_141298DC0* pChild30;              // 0x30
    ProtoString_1413B9650* pStr38;          // 0x38
    int nValue40;                           // 0x40

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141298DC0
void Message_141298DC0::Clear()
{
    if (aHasBits[0] & 0xFF)
    {
        memset(&nValue28, 0, (char*)&nValue2C - (char*)&nValue28 + sizeof(nValue2C));
        nValue18 = 0;
        nValue1C = 0x10;
        if (HasBit(2) && pStr20 != g_0000000141DEAF58)
            pStr20->Clear();
        nValue40 = 0;
        if (HasBit(6) && pChild30)
            pChild30->Clear();
        if (HasBit(7) && pStr38 != g_0000000141DEAF58)
            pStr38->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
