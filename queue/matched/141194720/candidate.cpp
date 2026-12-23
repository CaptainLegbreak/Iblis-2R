// Clears the message: its nested inlined child messages, scalar value, presence bits and unknown fields.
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

struct UnknownField_141194720
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141194720
{
    UnknownField_141194720* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141194720
{
    UnknownFields_141194720* pFields;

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

struct Message_1411979D0;
namespace bgs { namespace protocol { 
struct Variant
{
    void Clear();   // 0x00000001411979D0
};
}}

struct GrandChild_141194720
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141194720 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aValues18[5];              // 0x18

    void Clear()
    {
        memset(aValues18, 0, sizeof(aValues18));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Child_141194720
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141194720 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    GrandChild_141194720* pFirst;           // 0x18
    Message_1411979D0* pSecond;             // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 3)
        {
            if (HasBit(0) && pFirst)
                pFirst->Clear();
            if (HasBit(1) && pSecond)
                ((bgs::protocol::Variant*)pSecond)->Clear();
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141194720
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141194720 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_141194720* pChild;                // 0x18
    int nValue20;                           // 0x20

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141194720
void Message_141194720::Clear()
{
    if (aHasBits[0] & 3)
    {
        if (HasBit(0) && pChild)
            pChild->Clear();
        nValue20 = 0;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
