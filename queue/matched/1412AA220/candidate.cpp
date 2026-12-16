// Clears the message: its strings and child messages when set, its presence bits and its unknown fields.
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

// static: LTCG proved its address is never taken, so stores and calls keep it cached in r8.
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_1412AA220
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1412AA220
{
    UnknownField_1412AA220* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1412AA220
{
    UnknownFields_1412AA220* pFields;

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

struct ChildA_1412AA220
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412AA220 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    unsigned long long nValue;              // 0x20

    __forceinline void Clear()
    {
        if (aHasBits[0] & 7)
        {
            memset(&nValue, 0, sizeof(nValue));
            if ((aHasBits[0] & 1) && pName != g_0000000141DEAF58)
                pName->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct ChildB_1412AA220
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412AA220 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18

    void Clear()
    {
        if ((aHasBits[0] & 1) && pName != g_0000000141DEAF58)
            pName->Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1412AA220
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1412AA220 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    ProtoString_1413B9650* pThird;          // 0x28
    ChildA_1412AA220* pChildA;              // 0x30
    ChildB_1412AA220* pChildB;              // 0x38
    ProtoString_1413B9650* pFourth;         // 0x40
    ChildA_1412AA220* pChildC;              // 0x48

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412AA220
void Message_1412AA220::Clear()
{
    if (aHasBits[0] & 0x7F)
    {
        if (HasBit(0) && pFirst != g_0000000141DEAF58)
            pFirst->Clear();
        if (HasBit(1) && pSecond != g_0000000141DEAF58)
            pSecond->Clear();
        if (HasBit(2) && pThird != g_0000000141DEAF58)
            pThird->Clear();
        if (HasBit(3) && pChildA)
            pChildA->Clear();
        if (HasBit(4) && pChildB)
            pChildB->Clear();
        if (HasBit(5) && pFourth != g_0000000141DEAF58)
            pFourth->Clear();
        if (HasBit(6) && pChildC)
            pChildC->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
