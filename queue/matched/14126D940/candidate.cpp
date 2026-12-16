// Clears the message: its scalar blocks, four strings, four repeated fields, presence bits and unknown fields.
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

struct UnknownField_14126D940
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14126D940
{
    UnknownField_14126D940* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14126D940
{
    UnknownFields_14126D940* pFields;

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

struct Item_14126D940
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_14126D940
{
    Item_14126D940** ppItems;   // 0x00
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

struct StringList_14126D940
{
    ProtoString_1413B9650** ppStrings;   // 0x00
    int nCount;                          // 0x08
    int nAllocated;                      // 0x0C
    int nTotal;                          // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppStrings[i]->Clear();
        nCount = 0;
    }
};

struct Message_14126D940
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14126D940 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long aValues18[3];        // 0x18
    List_1407245B0 tList30;                 // 0x30
    char pad40[0x8];                        // 0x40
    int nValue48;                           // 0x48
    bool bValue4C;                          // 0x4C
    char pad4D[0x3];                        // 0x4D
    unsigned long long nValue50;            // 0x50
    ItemList_14126D940 tItems58;            // 0x58
    ProtoString_1413B9650* pStr70;          // 0x70
    ItemList_14126D940 tItems78;            // 0x78
    StringList_14126D940 tStrings90;        // 0x90
    int nValueA8;                           // 0xA8
    int nValueAC;                           // 0xAC
    ProtoString_1413B9650* pStrB0;          // 0xB0
    ProtoString_1413B9650* pStrB8;          // 0xB8
    ProtoString_1413B9650* pStrC0;          // 0xC0
    int nValueC8;                           // 0xC8

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014126D940
void Message_14126D940::Clear()
{
    if (aHasBits[0] & 0xBF)
    {
        memset(aValues18, 0, sizeof(aValues18));
        nValue48 = 0;
        nValue50 = 0;
    }
    // non-original: LTCG hoists g_0000000141DEAF58 across string clears
    auto* pEmpty = g_0000000141DEAF58;
    if (aHasBits[0] & 0xCD00)
    {
        bValue4C = false;
        nValueA8 = 0;
        if (HasBit(11) && pStr70 != pEmpty)
            pStr70->Clear();
        if (HasBit(14) && pStrB0 != pEmpty)
            pStrB0->Clear();
        if (HasBit(15) && pStrB8 != pEmpty)
            pStrB8->Clear();
    }
    if (aHasBits[0] & 0x70000)
    {
        nValueAC = 0;
        nValueC8 = 0;
        if (HasBit(18) && pStrC0 != pEmpty)
            pStrC0->Clear();
    }
    sub_00000001407245B0(&tList30);
    tItems58.Clear();
    tItems78.Clear();
    tStrings90.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
