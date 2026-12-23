// Clears the message: its extensions, its scalars and strings when set (one back to its default), its lists, its presence bits and its unknown fields.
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

    void Assign(const ProtoString_1413B9650& tOther);
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_14129B4B0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14129B4B0
{
    UnknownField_14129B4B0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14129B4B0
{
    UnknownFields_14129B4B0* pFields;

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


extern ProtoString_1413B9650* g_0000000141E10408;   // 0x0000000141E10408

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

inline void ProtoString_1413B9650::Assign(const ProtoString_1413B9650& tOther)
{
    if (this != &tOther)
        ((String_140035890*)this)->assign(tOther.pData, tOther.nSize);
}

struct ExtensionSet_14129B4B0
{
    char aData[0x28];
};

void sub_0000000140AAA880(void* pExtensions);   // 0x0000000140AAA880

struct Item_1407245B0;
struct List_1407245B0
{
    Item_1407245B0** ppItems;
    int nCount;
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Item_14129B4B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_14129B4B0
{
    Item_14129B4B0** ppItems;   // 0x00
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

struct Message_14129B4B0
{
    void* pVtbl;                            // 0x00
    ExtensionSet_14129B4B0 tExtensions;     // 0x08
    UnknownFieldSet_14129B4B0 tUnknown;     // 0x30
    unsigned int aHasBits[1];               // 0x38
    int nCachedSize;                        // 0x3C
    int nValue40;                           // 0x40
    int nValue44;                           // 0x44
    List_1407245B0 tList;                   // 0x48
    char pad58[0x8];                        // 0x58
    ItemList_14129B4B0 tItems;              // 0x60
    int nValue78;                           // 0x78
    int nValue7C;                           // 0x7C
    ProtoString_1413B9650* pName;           // 0x80
    ProtoString_1413B9650* pText;           // 0x88
    int nValue90;                           // 0x90
    bool bFlag94;                           // 0x94

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014129B4B0
void Message_14129B4B0::Clear()
{
    sub_0000000140AAA880((void*)&tExtensions);
    if (aHasBits[0] & 0xF3)
    {
        memset(&nValue40, 0, (char*)&nValue44 - (char*)&nValue40 + sizeof(nValue44));
        nValue78 = 0;
        nValue7C = 1;
        if (HasBit(6) && pName != g_0000000141DEAF58)
            pName->Clear();
        if (HasBit(7))
        {
            if (pText != g_0000000141E10408)
                pText->Assign(*g_0000000141E10408);
        }
    }
    if (aHasBits[0] & 0x300)
    {
        nValue90 = 0;
        bFlag94 = true;
    }
    sub_00000001407245B0(&tList);
    tItems.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
