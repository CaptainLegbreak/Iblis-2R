// Clears the message: its child messages and string when set, its repeated fields, its oneof, its presence bits and its unknown fields.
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

struct UnknownField_1411A54D0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411A54D0
{
    UnknownField_1411A54D0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411A54D0
{
    UnknownFields_1411A54D0* pFields;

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

struct Message_14119CD90
{
    void Clear();   // 0x000000014119CD90
};

struct Message_14073EF30
{
    void Clear();   // 0x000000014073EF30
};

struct Item_1411A54D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_1411A54D0
{
    Item_1411A54D0** ppItems;   // 0x00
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

struct IntList_1411A54D0
{
    int nCount;                 // 0x00
    int nTotal;                 // 0x04
    void* pRep;                 // 0x08

    void Clear()
    {
        nCount = 0;
    }
};

struct Child_1411A54D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411A54D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ItemList_1411A54D0 tItems;              // 0x18
    int nValuesCachedSize;                  // 0x30
    IntList_1411A54D0 tValues;              // 0x38
    ProtoString_1413B9650* pName;           // 0x48

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear(ProtoString_1413B9650* pEmpty)
    {
        if (HasBit(2) && pName != pEmpty)
            pName->Clear();
        tItems.Clear();
        tValues.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Kind_1411A54D0
{
    virtual ~Kind_1411A54D0();
};

struct Message_1411A54D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411A54D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14119CD90* pFirst;              // 0x18
    Message_14073EF30* pSecond;             // 0x20
    ProtoString_1413B9650* pThird;          // 0x28
    List_1407245B0 tListA;                  // 0x30
    List_1407245B0 tListB;                  // 0x48
    List_1407245B0 tListC;                  // 0x60
    Child_1411A54D0* pChild;                // 0x78
    int nValue;                             // 0x80
    Kind_1411A54D0* pKind;                  // 0x88
    int nKindCase;                          // 0x90

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void ClearKind()
    {
        switch (nKindCase)
        {
        case 110:
            delete pKind;
            break;
        }
        nKindCase = 0;
    }

    void Clear();
};

// 0x00000001411A54D0
void Message_1411A54D0::Clear()
{
    if (aHasBits[0] & 0x8F)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        auto* pEmpty = g_0000000141DEAF58;
        if (HasBit(2) && pThird != pEmpty)
            pThird->Clear();
        nValue = 1;
        if (HasBit(7) && pChild)
            pChild->Clear(pEmpty);
    }
    sub_00000001407245B0(&tListA);
    sub_00000001407245B0(&tListB);
    sub_00000001407245B0(&tListC);
    ClearKind();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
