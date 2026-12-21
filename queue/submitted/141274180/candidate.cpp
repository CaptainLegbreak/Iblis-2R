// Clears the message: its child messages when set, its defaults, its presence bits and its unknown fields.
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


struct UnknownField_141274180
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141274180
{
    UnknownField_141274180* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141274180
{
    UnknownFields_141274180* pFields;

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

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_140A98A80;
struct Message_1412090C0;
struct Message_1412090C0 {
    static void Clear(Message_1412090C0* pThis); // 0x00000001412090C0
};
// Message_1412090C0::Clear declaration moved to stub struct above
void Clear(Message_140A98A80* pThis);   // 0x0000000140A98A80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct ChildA_141274180
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141274180 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char pad18[0x8];                        // 0x18
    int nValue;                             // 0x20
    char pad24[0xC];                        // 0x24
    List_1407245B0 tFirst;                  // 0x30
    List_1407245B0 tSecond;                 // 0x48
    List_1407245B0 tThird;                  // 0x60

    void Clear()
    {
        nValue = 0;
        sub_00000001407245B0(&tFirst);
        sub_00000001407245B0(&tSecond);
        sub_00000001407245B0(&tThird);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct ChildB_141274180
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141274180 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    Message_1412090C0* pSecond;             // 0x20
    Message_1412090C0* pThird;              // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x7)
        {
            if (HasBit(0) && pFirst != g_0000000141DEAF58)
                pFirst->Clear();
            if (HasBit(1) && pSecond)
                Message_1412090C0::Clear(pSecond);
            if (HasBit(2) && pThird)
                Message_1412090C0::Clear(pThird);
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141274180
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141274180 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140A98A80* pFirst;              // 0x18
    ChildA_141274180* pSecond;              // 0x20
    bool bThird;                            // 0x28
    int nFourth;                            // 0x2C
    ChildB_141274180* pFifth;               // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141274180
void Message_141274180::Clear()
{
    if (aHasBits[0] & 0x1F)
    {
        if (HasBit(0) && pFirst)
            ::Clear(pFirst);
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        bThird = true;
        nFourth = 0;
        if (HasBit(4) && pFifth)
            pFifth->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
