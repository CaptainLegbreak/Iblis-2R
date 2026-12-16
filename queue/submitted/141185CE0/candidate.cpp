// Clears the message: its child messages when set, its repeated fields, its presence bits and its unknown fields.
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

struct UnknownField_141185CE0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141185CE0
{
    UnknownField_141185CE0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141185CE0
{
    UnknownFields_141185CE0* pFields;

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

struct Message_14117CA30;
void sub_000000014117CA30(Message_14117CA30* pThis);   // 0x000000014117CA30

struct List_1407245B0
{
    void** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Item_141185CE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_141185CE0
{
    Item_141185CE0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppItems[i]->Clear();
        nCount = 0;
    }
};

struct IntList_141185CE0
{
    int* pData;                 // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C

    void Clear()
    {
        nCount = 0;
    }
};

struct ChildA_141185CE0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141185CE0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    int nFirst;                             // 0x18
    int nSecond;                            // 0x1C

    void Clear()
    {
        if (aHasBits[0] & 0x1F)
        {
            memset(&nFirst, 0, sizeof(nFirst));
            nSecond = 1;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct ChildB_141185CE0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141185CE0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    unsigned long long nValue;              // 0x20
    IntList_141185CE0 tValues;              // 0x28
    int nLast;                              // 0x38

    void Clear()
    {
        if (aHasBits[0] & 0xDF)
        {
            memset(&nValue, 0, sizeof(nValue));
            memset(&nLast, 0, sizeof(nLast));
            if ((aHasBits[0] & 1) && pName != g_0000000141DEAF58)
                pName->Clear();
        }
        tValues.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct ChildC_141185CE0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141185CE0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    bool aFlags[5];                         // 0x18

    void Clear()
    {
        if (aHasBits[0] & 0x1F)
            memset(aFlags, 0, sizeof(aFlags));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct ChildD_141185CE0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141185CE0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    IntList_141185CE0 tValues;              // 0x18
    ProtoString_1413B9650* pName;           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (HasBit(1) && pName != g_0000000141DEAF58)
            pName->Clear();
        tValues.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141185CE0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141185CE0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14117CA30* pFirst;              // 0x18
    ChildA_141185CE0* pSecond;              // 0x20
    ChildB_141185CE0* pThird;               // 0x28
    ItemList_141185CE0 tFirstItems;         // 0x30
    ItemList_141185CE0 tSecondItems;        // 0x48
    List_1407245B0 tList;                   // 0x60
    char pad70[0x8];                        // 0x70
    ChildC_141185CE0* pFourth;              // 0x78
    ChildD_141185CE0* pFifth;               // 0x80

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141185CE0
void Message_141185CE0::Clear()
{
    if (aHasBits[0] & 0xC7)
    {
        if (HasBit(0) && pFirst)
            sub_000000014117CA30(pFirst);
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pThird)
            pThird->Clear();
        if (HasBit(6) && pFourth)
            pFourth->Clear();
        if (HasBit(7) && pFifth)
            pFifth->Clear();
    }
    tFirstItems.Clear();
    tSecondItems.Clear();
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
