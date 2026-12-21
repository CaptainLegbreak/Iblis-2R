// Clears the message: its child messages and string when set, its presence bits and its unknown fields.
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

struct UnknownField_141204780
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141204780
{
    UnknownField_141204780* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141204780
{
    UnknownFields_141204780* pFields;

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

struct Message_140754770
{
    void Clear();   // 0x0000000140754770
};

struct Child_141204780
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141204780 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    unsigned long long aValues[2];          // 0x18

    void Clear()
    {
        memset(aValues, 0, sizeof(aValues));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_141204780
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141204780 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140754770* pFirst;              // 0x18
    Child_141204780* pSecond;               // 0x20
    ProtoString_1413B9650* pName;           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141204780
void Message_141204780::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pName != g_0000000141DEAF58)
            pName->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
