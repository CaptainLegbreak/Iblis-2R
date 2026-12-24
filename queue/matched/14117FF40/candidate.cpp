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

struct ProtoString_14132B2C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct UnknownField_14117FF40
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_14117FF40
{
    UnknownField_14117FF40* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14117FF40
{
    UnknownFields_14117FF40* pFields;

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

struct Message_1406E4A70
{
    void Clear();   // 0x00000001406E4A70
};

struct Child_14117FF40
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14117FF40 tUnknown;     // 0x08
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

struct Message_14117FF40
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14117FF40 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_1406E4A70* pFirst;              // 0x18
    Child_14117FF40* pSecond;               // 0x20
    ProtoString_14132B2C0* pName;           // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014117FF40
void Message_14117FF40::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pName != g_0000000141CFBD30)
            pName->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
