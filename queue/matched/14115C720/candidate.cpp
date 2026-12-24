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

struct UnknownField_14115C720
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_14115C720
{
    UnknownField_14115C720* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14115C720
{
    UnknownFields_14115C720* pFields;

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

struct Message_1406E2710;
struct Message_1406E2710 {
    static void Clear(Message_1406E2710* pThis); // 0x00000001406E2710
};
// Message_1406E2710::Clear declaration moved to stub struct above

struct Message_1406CF230;
struct Message_1406CF230 {
    static void Clear(Message_1406CF230* pThis); // 0x00000001406CF230
};
// Message_1406CF230::Clear declaration moved to stub struct above

struct Message_14111A060;
void sub_000000014111A060(Message_14111A060* pThis);   // 0x000000014111A060
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;
    int nCount;
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Child_14115C720
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14115C720 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406CF230* pFirst;              // 0x18
    ProtoString_14132B2C0* pName;           // 0x20
    List_1406B48B0 tList;                   // 0x28
    char pad38[0x8];                        // 0x38
    Message_14111A060* pThird;              // 0x40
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
                Message_1406CF230::Clear(pFirst);
            if (HasBit(1) && pName != g_0000000141CFBD30)
                pName->Clear();
            nValue48 = 1;
            if (HasBit(4) && pThird)
                sub_000000014111A060(pThird);
        }
        sub_00000001406B48B0(&tList);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14115C720
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14115C720 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406E2710* pFirst;              // 0x18
    Child_14115C720* pSecond;               // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014115C720
void Message_14115C720::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pFirst)
            Message_1406E2710::Clear(pFirst);
        if (HasBit(1) && pSecond)
            pSecond->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
