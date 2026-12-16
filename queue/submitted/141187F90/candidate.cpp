// Clears the message: its four inlined child messages, presence bits and unknown fields.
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

struct UnknownField_141187F90
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141187F90
{
    UnknownField_141187F90* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141187F90
{
    UnknownFields_141187F90* pFields;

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

struct Child0_141187F90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141187F90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue18;            // 0x18
    ProtoString_1413B9650* pName;           // 0x20
    List_1407245B0 tList28;                 // 0x28
    char pad38[0x8];                        // 0x38
    unsigned long long nValue40;            // 0x40
    int nValue48;                           // 0x48

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xBF)
        {
            memset(&nValue18, 0, sizeof(nValue18));
            if (HasBit(4) && pName != g_0000000141DEAF58)
                pName->Clear();
            nValue48 = 0;
        }
        nValue40 = 0;
        sub_00000001407245B0(&tList28);
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child1_141187F90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141187F90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char aValues18[11];                     // 0x18

    void Clear()
    {
        memset(aValues18, 0, sizeof(aValues18));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child2_141187F90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141187F90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long aValues18[2];        // 0x18

    void Clear()
    {
        if (aHasBits[0] & 0x3F)
            memset(aValues18, 0, sizeof(aValues18));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child3_141187F90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141187F90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18

    void Clear()
    {
        if (aHasBits[0] & 1)
        {
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141187F90
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141187F90 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child0_141187F90* pChild0;              // 0x18
    Child1_141187F90* pChild1;              // 0x20
    Child2_141187F90* pChild2;              // 0x28
    Child3_141187F90* pChild3;              // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141187F90
void Message_141187F90::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0) && pChild0)
            pChild0->Clear();
        if (HasBit(1) && pChild1)
            pChild1->Clear();
        if (HasBit(2) && pChild2)
            pChild2->Clear();
        if (HasBit(3) && pChild3)
            pChild3->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
