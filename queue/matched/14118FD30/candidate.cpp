// Clears the message: its child when set, its presence bits and its unknown fields.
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

struct UnknownField_14118FD30
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A03A60
};

struct UnknownFields_14118FD30
{
    UnknownField_14118FD30* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_14118FD30
{
    UnknownFields_14118FD30* pFields;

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

struct Message_141100090
{
    void Clear();   // 0x0000000141100090
};

struct Message_141105950
{
    void Clear();   // 0x0000000141105950
};

struct Child_14118FD30
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14118FD30 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_141100090* pFirst;              // 0x18
    int nValue;                             // 0x20
    bool aFlags[3];                         // 0x24
    bool bLast;                             // 0x27
    unsigned long long nWide;               // 0x28
    Message_141105950* pSecond;             // 0x30
    int nCount;                             // 0x38

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xFF)
        {
            memset(&nValue, 0, (char*)&aFlags[2] - (char*)&nValue + sizeof(aFlags[2]));
            if (HasBit(1) && pFirst)
                pFirst->Clear();
            nWide = 0;
            if (HasBit(6) && pSecond)
                pSecond->Clear();
            nCount = 0;
        }
        bLast = false;
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_14118FD30
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_14118FD30 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Child_14118FD30* pChild;                // 0x18

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x000000014118FD30
void Message_14118FD30::Clear()
{
    if (HasBit(0) && pChild)
        pChild->Clear();
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
