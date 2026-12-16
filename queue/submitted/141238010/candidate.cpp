// Clears the message: its scalar and child messages when set, its presence bits and its unknown fields.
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

struct UnknownField_141238010
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141238010
{
    UnknownField_141238010* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141238010
{
    UnknownFields_141238010* pFields;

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

struct RepeatedField_141238010
{
    void* pElements;    // 0x00
    int nCount;         // 0x08
    int nTotal;         // 0x0C

    void Clear()
    {
        nCount = 0;
    }
};

struct RepeatedPtrField_141238010
{
    void** ppElements;  // 0x00
    int nCount;         // 0x08
    int nAllocated;     // 0x0C
    int nTotal;         // 0x10

    void Clear()
    {
        nCount = 0;
    }
};

struct First_141238010
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141238010 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    RepeatedField_141238010 tFirst;         // 0x20
    int n30;                                // 0x30
    int nValueA;                            // 0x34
    int nValueB;                            // 0x38
    int n3C;                                // 0x3C
    RepeatedPtrField_141238010 tSecond;     // 0x40
    RepeatedPtrField_141238010 tThird;      // 0x58
    RepeatedPtrField_141238010 tFourth;     // 0x70

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0x1D)
        {
            memset(&nValueA, 0, reinterpret_cast<char*>(&nValueB) - reinterpret_cast<char*>(&nValueA) + sizeof(nValueB));
            if (HasBit(0) && pName != g_0000000141DEAF58)
                pName->Clear();
        }
        tFirst.Clear();
        tSecond.Clear();
        tThird.Clear();
        tFourth.Clear();
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Second_141238010
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141238010 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long nValue;              // 0x18
    int nNumber;                            // 0x20
    bool bFirst;                            // 0x24
    bool bSecond;                           // 0x25
    bool bThird;                            // 0x26

    void Clear()
    {
        if (aHasBits[0] & 0xFF)
            memset(&nValue, 0, sizeof(nValue));
        if (aHasBits[0] & 0x7F00)
            memset(&nNumber, 0, reinterpret_cast<char*>(&bThird) - reinterpret_cast<char*>(&nNumber) + sizeof(bThird));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141238010
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141238010 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    First_141238010* pFirst;                // 0x18
    Second_141238010* pSecond;              // 0x20
    int nValue;                             // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141238010
void Message_141238010::Clear()
{
    if (aHasBits[0] & 7)
    {
        nValue = 0;
        if (HasBit(1) && pFirst)
            pFirst->Clear();
        if (HasBit(2) && pSecond)
            pSecond->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
