// Clears the message: its two sub-messages when set, its number and flag, its presence bits and its unknown fields.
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

struct UnknownField_141218CB0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_141218CB0
{
    UnknownField_141218CB0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_141218CB0
{
    UnknownFields_141218CB0* pFields;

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

struct SubA_141218CB0;
struct SubB_141218CB0;
void sub_0000000141185CE0(SubA_141218CB0* pMessage);   // 0x0000000141185CE0
void sub_00000001411788A0(SubB_141218CB0* pMessage);   // 0x00000001411788A0

struct Message_141218CB0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_141218CB0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    SubA_141218CB0* pFirst;                 // 0x18
    unsigned long long nValue;              // 0x20
    SubB_141218CB0* pSecond;                // 0x28
    bool bFlag;                             // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141218CB0
void Message_141218CB0::Clear()
{
    if (aHasBits[0] & 0xF)
    {
        if (HasBit(0))
        {
            if (pFirst)
                sub_0000000141185CE0(pFirst);
        }
        nValue = 0;
        if (HasBit(2))
        {
            if (pSecond)
                sub_00000001411788A0(pSecond);
        }
        bFlag = false;
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
