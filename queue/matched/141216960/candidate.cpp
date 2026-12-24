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

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }

    void Assign(const ProtoString_14132B2C0& tOther);
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct UnknownField_141216960
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_141216960
{
    UnknownField_141216960* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141216960
{
    UnknownFields_141216960* pFields;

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


extern ProtoString_14132B2C0* g_0000000141D211E8;   // 0x0000000141D211E8

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

inline void ProtoString_14132B2C0::Assign(const ProtoString_14132B2C0& tOther)
{
    if (this != &tOther)
        ((String_1400357E0*)this)->assign(tOther.pData, tOther.nSize);
}

struct ExtensionSet_141216960
{
    char aData[0x28];
};

void sub_0000000140A30A30(void* pExtensions);   // 0x0000000140A30A30

struct Item_1406B48B0;
struct List_1406B48B0
{
    Item_1406B48B0** ppItems;
    int nCount;
};

void sub_00000001406B48B0(List_1406B48B0* pThis);   // 0x00000001406B48B0

struct Item_141216960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct ItemList_141216960
{
    Item_141216960** ppItems;   // 0x00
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

struct Message_141216960
{
    void* pVtbl;                            // 0x00
    ExtensionSet_141216960 tExtensions;     // 0x08
    UnknownFieldSet_141216960 tUnknown;     // 0x30
    unsigned int aHasBits[1];               // 0x38
    int nCachedSize;                        // 0x3C
    int nValue40;                           // 0x40
    int nValue44;                           // 0x44
    List_1406B48B0 tList;                   // 0x48
    char pad58[0x8];                        // 0x58
    ItemList_141216960 tItems;              // 0x60
    int nValue78;                           // 0x78
    int nValue7C;                           // 0x7C
    ProtoString_14132B2C0* pName;           // 0x80
    ProtoString_14132B2C0* pText;           // 0x88
    int nValue90;                           // 0x90
    bool bFlag94;                           // 0x94

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141216960
void Message_141216960::Clear()
{
    sub_0000000140A30A30((void*)&tExtensions);
    if (aHasBits[0] & 0xF3)
    {
        memset(&nValue40, 0, (char*)&nValue44 - (char*)&nValue40 + sizeof(nValue44));
        nValue78 = 0;
        nValue7C = 1;
        if (HasBit(6) && pName != g_0000000141CFBD30)
            pName->Clear();
        if (HasBit(7))
        {
            if (pText != g_0000000141D211E8)
                pText->Assign(*g_0000000141D211E8);
        }
    }
    if (aHasBits[0] & 0x300)
    {
        nValue90 = 0;
        bFlag94 = true;
    }
    sub_00000001406B48B0(&tList);
    tItems.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
