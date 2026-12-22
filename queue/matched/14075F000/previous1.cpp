// Clears the message: its string, child messages and fields when set, its repeated field, its presence bits and its unknown fields.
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

struct UnknownField_14075F000
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14075F000
{
    UnknownField_14075F000* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14075F000
{
    UnknownFields_14075F000* pFields;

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
    Item_1407245B0** ppItems;   // 0x00
    int nCount;                 // 0x08
    int nAllocated;             // 0x0C
    int nTotal;                 // 0x10
};

void sub_00000001407245B0(List_1407245B0* pThis);   // 0x00000001407245B0

struct Message_14075A140;
void sub_000000014075A140(Message_14075A140* pThis);   // 0x000000014075A140

struct Message_14075C670;
void sub_000000014075C670(Message_14075C670* pThis);   // 0x000000014075C670

struct Child_14075F000
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14075F000 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    char aFirst[8];                         // 0x18
    char aSecond[5];                        // 0x20

    void Clear()
    {
        if (aHasBits[0] & 0xFF)
            memset(aFirst, 0, sizeof(aFirst));
        if (aHasBits[0] & 0x1F00)
            memset(aSecond, 0, sizeof(aSecond));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14075F000
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14075F000 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    List_1407245B0 tList;                   // 0x20
    unsigned long long nValue38;            // 0x38
    Message_14075A140* pChild3;             // 0x40
    Message_14075C670* pChild4;             // 0x48
    Child_14075F000* pChild7;               // 0x50
    int nValue58;                           // 0x58

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014075F000
void Message_14075F000::Clear()
{
    if (aHasBits[0] & 0xFB)
    {
        memset(&nValue38, 0, sizeof(nValue38));
        if (HasBit(1) && pName != g_0000000141DEAF58)
            pName->Clear();
        if (HasBit(3) && pChild3)
            sub_000000014075A140(pChild3);
        if (HasBit(4) && pChild4)
            sub_000000014075C670(pChild4);
        nValue58 = 0;
        if (HasBit(7) && pChild7)
            pChild7->Clear();
    }
    sub_00000001407245B0(&tList);
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
