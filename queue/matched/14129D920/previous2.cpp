// Clears the message: its child messages when set, its presence bits and its unknown fields.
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

struct UnknownField_14129D920
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_14129D920
{
    UnknownField_14129D920* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14129D920
{
    UnknownFields_14129D920* pFields;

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

struct Message_1411C5D90;
namespace bgs { namespace protocol { 
struct Identity
{
    void Clear();   // 0x00000001411C5D90
};
}}

struct RepeatedField_14129D920
{
    void* pElements;    // 0x00
    int nCount;         // 0x08
    int nTotal;         // 0x0C

    void Clear()
    {
        nCount = 0;
    }
};

struct Leaf_14129D920
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14129D920 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (HasBit(0) && pName != g_0000000141DEAF58)
            pName->Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child_14129D920
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14129D920 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    List_1407245B0 tList;                   // 0x18
    RepeatedField_14129D920 tValues;        // 0x30
    char pad40[0x8];                        // 0x40
    unsigned long long nValue;              // 0x48
    Leaf_14129D920* pLeaf;                  // 0x50

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xC)
        {
            nValue = 0;
            if (HasBit(3) && pLeaf)
                pLeaf->Clear();
        }
        sub_00000001407245B0(&tList);
        tValues.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14129D920
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14129D920 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1411C5D90* pFirst;              // 0x18
    Child_14129D920* pSecond;               // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014129D920
void Message_14129D920::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pFirst)
            ((bgs::protocol::Identity*)pFirst)->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
