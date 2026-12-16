// Clears the message: its strings and child when set, its scalars, its repeated field, its presence bits and its unknown fields.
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


struct UnknownField_14117CA30
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14117CA30
{
    UnknownField_14117CA30* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14117CA30
{
    UnknownFields_14117CA30* pFields;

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

struct Child_14117CA30
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14117CA30 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char pad18[0x8];                        // 0x18
    int nValue;                             // 0x20

    void Clear()
    {
        nValue = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14117CA30
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14117CA30 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    List_1407245B0 tList;                   // 0x18
    ProtoString_1413B9650* pString30;       // 0x30
    unsigned long long nValue38;            // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    ProtoString_1413B9650* pString48;       // 0x48
    bool bValue50;                          // 0x50
    bool bValue51;                          // 0x51
    bool bValue52;                          // 0x52
    bool bValue53;                          // 0x53
    bool bValue54;                          // 0x54
    bool bValue55;                          // 0x55
    bool bValue56;                          // 0x56
    bool bValue57;                          // 0x57
    ProtoString_1413B9650* pString58;       // 0x58
    bool bValue60;                          // 0x60
    bool bValue61;                          // 0x61
    bool bValue62;                          // 0x62
    bool bValue63;                          // 0x63
    bool bValue64;                          // 0x64
    bool bValue65;                          // 0x65
    bool bValue66;                          // 0x66
    ProtoString_1413B9650* pString68;       // 0x68
    ProtoString_1413B9650* pString70;       // 0x70
    Child_14117CA30* pChild;                // 0x78

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014117CA30
void Message_14117CA30::Clear()
{
    unsigned int nBits = aHasBits[0];
    auto* pEmpty = g_0000000141DEAF58;
    if (nBits & 0xFE)
    {
        memset(&nValue38, 0, sizeof(nValue38));
        memset(&bValue50, 0, reinterpret_cast<char*>(&bValue51) - reinterpret_cast<char*>(&bValue50) + sizeof(bValue51));
        if (((nBits >> 2) & 1) && pString30 != pEmpty)
            pString30->Clear();
        if (HasBit(4) && pString40 != pEmpty)
            pString40->Clear();
        if (HasBit(5) && pString48 != pEmpty)
            pString48->Clear();
    }
    if (aHasBits[0] & 0xFF00)
    {
        memset(&bValue52, 0, reinterpret_cast<char*>(&bValue57) - reinterpret_cast<char*>(&bValue52) + sizeof(bValue57));
        memset(&bValue60, 0, reinterpret_cast<char*>(&bValue65) - reinterpret_cast<char*>(&bValue60) + sizeof(bValue65));
        if (HasBit(10) && pString58 != pEmpty)
            pString58->Clear();
        if (HasBit(15) && pString68 != pEmpty)
            pString68->Clear();
    }
    if (aHasBits[0] & 0x70000)
    {
        if (HasBit(16) && pString70 != pEmpty)
            pString70->Clear();
        bValue66 = false;
        if (HasBit(18) && pChild)
            pChild->Clear();
    }
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
