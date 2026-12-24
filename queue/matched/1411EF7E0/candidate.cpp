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


struct UnknownField_1411EF7E0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_1411EF7E0
{
    UnknownField_1411EF7E0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411EF7E0
{
    UnknownFields_1411EF7E0* pFields;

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

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Message_140A1ED50;
struct Message_141184880;
struct Message_141184880 {
    static void Clear(Message_141184880* pThis); // 0x0000000141184880
};
// Message_141184880::Clear declaration moved to stub struct above
void Clear(Message_140A1ED50* pThis);   // 0x0000000140A1ED50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct ChildA_1411EF7E0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EF7E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char pad18[0x8];                        // 0x18
    int nValue;                             // 0x20
    char pad24[0xC];                        // 0x24
    List_1406B48B0 tFirst;                  // 0x30
    List_1406B48B0 tSecond;                 // 0x48
    List_1406B48B0 tThird;                  // 0x60

    void Clear()
    {
        nValue = 0;
        sub_00000001406B48B0(&tFirst);
        sub_00000001406B48B0(&tSecond);
        sub_00000001406B48B0(&tThird);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct ChildB_1411EF7E0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EF7E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_14132B2C0* pFirst;          // 0x18
    Message_141184880* pSecond;             // 0x20
    Message_141184880* pThird;              // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x7)
        {
            if (HasBit(0) && pFirst != g_0000000141CFBD30)
                pFirst->Clear();
            if (HasBit(1) && pSecond)
                Message_141184880::Clear(pSecond);
            if (HasBit(2) && pThird)
                Message_141184880::Clear(pThird);
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411EF7E0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411EF7E0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140A1ED50* pFirst;              // 0x18
    ChildA_1411EF7E0* pSecond;              // 0x20
    bool bThird;                            // 0x28
    int nFourth;                            // 0x2C
    ChildB_1411EF7E0* pFifth;               // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411EF7E0
void Message_1411EF7E0::Clear()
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
