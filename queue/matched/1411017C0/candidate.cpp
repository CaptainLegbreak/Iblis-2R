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

struct UnknownField_1411017C0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_1411017C0
{
    UnknownField_1411017C0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411017C0
{
    UnknownFields_1411017C0* pFields;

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

struct Message_1410F8510;
void sub_00000001410F8510(Message_1410F8510* pThis);   // 0x00000001410F8510

struct List_1406B48B0
{
    void** ppItems;
    int nCount;
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Item_1411017C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_1411017C0
{
    Item_1411017C0** ppItems;   // 0x00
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

struct IntList_1411017C0
{
    int* pData;                 // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C

    void Clear()
    {
        nCount = 0;
    }
};

struct ChildA_1411017C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411017C0 tUnknown;     // 0x08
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

struct ChildB_1411017C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411017C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_14132B2C0* pName;           // 0x18
    unsigned long long nValue;              // 0x20
    IntList_1411017C0 tValues;              // 0x28
    int nLast;                              // 0x38

    void Clear()
    {
        if (aHasBits[0] & 0xDF)
        {
            memset(&nValue, 0, sizeof(nValue));
            memset(&nLast, 0, sizeof(nLast));
            if ((aHasBits[0] & 1) && pName != g_0000000141CFBD30)
                pName->Clear();
        }
        tValues.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct ChildC_1411017C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411017C0 tUnknown;     // 0x08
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

struct ChildD_1411017C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411017C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    IntList_1411017C0 tValues;              // 0x18
    ProtoString_14132B2C0* pName;           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (HasBit(1) && pName != g_0000000141CFBD30)
            pName->Clear();
        tValues.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411017C0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411017C0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1410F8510* pFirst;              // 0x18
    ChildA_1411017C0* pSecond;              // 0x20
    ChildB_1411017C0* pThird;               // 0x28
    ItemList_1411017C0 tFirstItems;         // 0x30
    ItemList_1411017C0 tSecondItems;        // 0x48
    List_1406B48B0 tList;                   // 0x60
    char pad70[0x8];                        // 0x70
    ChildC_1411017C0* pFourth;              // 0x78
    ChildD_1411017C0* pFifth;               // 0x80

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411017C0
void Message_1411017C0::Clear()
{
    if (aHasBits[0] & 0xC7)
    {
        if (HasBit(0) && pFirst)
            sub_00000001410F8510(pFirst);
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
    sub_00000001406B48B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
