// Clears the message: its child, strings and fields when set, its repeated fields, its presence bits and its unknown fields.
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

struct UnknownField_1411CBD30
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411CBD30
{
    UnknownField_1411CBD30* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411CBD30
{
    UnknownFields_1411CBD30* pFields;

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

struct Message_141179810
{
    void Clear();   // 0x0000000141179810
};

struct RepeatedField_1411CBD30
{
    void* pElements;   // 0x00
    int nSize;         // 0x08
    int nTotal;        // 0x0C

    void Clear()
    {
        nSize = 0;
    }
};

struct Message_1411CBD30
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411CBD30 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_141179810* pChild;              // 0x18
    List_1407245B0 tList;                   // 0x20
    unsigned long long nValue38;            // 0x38
    ProtoString_1413B9650* pStr3;           // 0x40
    RepeatedField_1411CBD30 tRepeated;      // 0x48
    ProtoString_1413B9650* pStr6;           // 0x58
    ProtoString_1413B9650* pStr7;           // 0x60
    ProtoString_1413B9650* pStr8;           // 0x68
    ProtoString_1413B9650* pStr10;          // 0x70
    bool bValue78;                          // 0x78

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411CBD30
void Message_1411CBD30::Clear()
{
    ProtoString_1413B9650* pEmpty;
    if (aHasBits[0] & 0xEB)
    {
        memset(&nValue38, 0, sizeof(nValue38));
        if (HasBit(1) && pChild)
            pChild->Clear();
        pEmpty = g_0000000141DEAF58;
        if (HasBit(3) && pStr3 != pEmpty)
            pStr3->Clear();
        if (HasBit(6) && pStr6 != pEmpty)
            pStr6->Clear();
        if (HasBit(7) && pStr7 != pEmpty)
            pStr7->Clear();
    }
    else
    {
        pEmpty = g_0000000141DEAF58;
    }
    if (aHasBits[0] & 0x700)
    {
        if (HasBit(8) && pStr8 != pEmpty)
            pStr8->Clear();
        bValue78 = false;
        if (HasBit(10) && pStr10 != pEmpty)
            pStr10->Clear();
    }
    sub_00000001407245B0(&tList);
    tRepeated.Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
