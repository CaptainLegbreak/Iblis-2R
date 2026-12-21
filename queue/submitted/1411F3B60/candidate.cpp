// Clears the message: its child messages when set, its presence bits and its unknown fields.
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

struct UnknownField_1411F3B60
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411F3B60
{
    UnknownField_1411F3B60* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411F3B60
{
    UnknownFields_1411F3B60* pFields;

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
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14119CD90
{
    void Clear();   // 0x000000014119CD90
};

struct Child_1411F3B60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411F3B60 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pFirst;              // 0x18
    ProtoString_1413B9650* pName;           // 0x20
    List_1407245B0 tList;                   // 0x28
    unsigned long long nValue;              // 0x40

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xB)
        {
            if (HasBit(0) && pFirst)
                pFirst->Clear();
            if (HasBit(1) && pName != g_0000000141DEAF58)
                pName->Clear();
            nValue = 0;
        }
        sub_00000001407245B0(&tList);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411F3B60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411F3B60 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pFirst;              // 0x18
    Message_140752410* pSecond;             // 0x20
    Message_14119CD90* pThird;              // 0x28
    Child_1411F3B60* pFourth;               // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411F3B60
void Message_1411F3B60::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pThird)
            pThird->Clear();
        if (HasBit(3) && pFourth)
            pFourth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
