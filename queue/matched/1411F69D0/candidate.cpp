// Clears the message: its three child messages when set, its presence bits and its unknown fields.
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

struct UnknownField_1411F69D0
{
    void* p0;
    void* p8;
    void Delete();   // 0x0000000140A7D770
};

struct UnknownFields_1411F69D0
{
    UnknownField_1411F69D0* pData;   // 0x00
    unsigned long long nSize;        // 0x08
};

struct UnknownFieldSet_1411F69D0
{
    UnknownFields_1411F69D0* pFields;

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

struct Message_140752410
{
    void Clear();   // 0x0000000140752410
};

struct Message_14119CD90
{
    void Clear();   // 0x000000014119CD90
};

struct Message_1411A9720;
void sub_00000001411A9720(Message_1411A9720* pThis);   // 0x00000001411A9720

struct Child_1411F69D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411F69D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_14119CD90* pFirst;              // 0x18
    Message_1411A9720* pSecond;             // 0x20
    Message_1411A9720* pThird;              // 0x28
    unsigned long long nValue30;            // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 0xF)
        {
            if (HasBit(0) && pFirst)
                pFirst->Clear();
            if (HasBit(1) && pSecond)
                sub_00000001411A9720(pSecond);
            if (HasBit(2) && pThird)
                sub_00000001411A9720(pThird);
            nValue30 = 0;
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1411F69D0
{
    void* pVtbl;                            // 0x00
    UnknownFieldSet_1411F69D0 tUnknown;     // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Message_140752410* pFirst;              // 0x18
    Message_140752410* pSecond;             // 0x20
    Child_1411F69D0* pThird;                // 0x28

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001411F69D0
void Message_1411F69D0::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0) && pFirst)
            pFirst->Clear();
        if (HasBit(1) && pSecond)
            pSecond->Clear();
        if (HasBit(2) && pThird)
            pThird->Clear();
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
