// Clears the message: its two child messages (second inlined), presence bits and unknown fields.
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

struct UnknownField_1411E0F60
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411E0F60
{
    UnknownField_1411E0F60* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411E0F60
{
    UnknownFields_1411E0F60* pFields;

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

struct Message_140752410;
struct Message_140752410 {
    static void Clear(Message_140752410* pThis); // 0x0000000140752410
};
// Message_140752410::Clear declaration moved to stub struct above

struct Message_14073EF30;
struct Message_14073EF30 {
    static void Clear(Message_14073EF30* pThis); // 0x000000014073EF30
};
// Message_14073EF30::Clear declaration moved to stub struct above

struct Message_14119E720;
void sub_000000014119E720(Message_14119E720* pThis);   // 0x000000014119E720
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Child_1411E0F60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411E0F60 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14073EF30* pFirst;              // 0x18
    ProtoString_1413B9650* pName;           // 0x20
    List_1407245B0 tList;                   // 0x28
    char pad38[0x8];                        // 0x38
    Message_14119E720* pThird;              // 0x40
    int nValue48;                           // 0x48

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x17)
        {
            if (HasBit(0) && pFirst)
                Message_14073EF30::Clear(pFirst);
            if (HasBit(1) && pName != g_0000000141DEAF58)
                pName->Clear();
            nValue48 = 1;
            if (HasBit(4) && pThird)
                sub_000000014119E720(pThird);
        }
        sub_00000001407245B0(&tList);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411E0F60
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411E0F60 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pFirst;              // 0x18
    Child_1411E0F60* pSecond;               // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411E0F60
void Message_1411E0F60::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pFirst)
            Message_140752410::Clear(pFirst);
        if (HasBit(1) && pSecond)
            pSecond->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
